#!/usr/bin/env python3
"""Convierte los @wrap restantes (ABI del DCB: `INSTANCE * my, int64_t * params`) en funciones con firma C real.
Uso: typed_wraps.py <modulo> [--apply] [--verbose]
Para cada `@wrap f` cuya funcion `bgdn_w_f` se pueda reescribir mecanicamente:
  * parametros reales p0..pN con el tipo de la firma del .bgdn (I/P/B/W/V/+ -> int64_t, D -> double, F -> float, S -> const char *);
  * `INSTANCE * my` como primer parametro solo si el cuerpo usa `my` (la plantilla pasa `me`);
  * `string_get( params[k] )` -> pk y se quita `string_discard( params[k] )` (lo hace el backend); `D( k )`/`RET_D( v )` -> pk / `return ( v )`;
  * retorno double/float segun el modulo (TYPE_DOUBLE/TYPE_FLOAT); los que devuelven cadena se dejan como estan;
  * las llamadas `bgdn_w_otra( my, params )` a otro @wrap convertido pasan a `bgdn_otra( [my,] p0, ... )`;
  * si el cuerpo pasa `params` como array a otra funcion (`&params[ 2 ]`, `params`), la funcion declara un array local con sus parametros
    (el coste de siempre, pero solo ahi) y el resto sigue con parametros reales.
La funcion nueva `bgdn_<nombre>` se escribe en libmod_<m>.bgdn y la plantilla pasa a `bgdn_<nombre>( [me,] $0, $1, $s2 ... )`.
Lo que no se puede reescribir con seguridad se deja como @wrap y se lista."""
import re, sys, os, glob
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
mod = sys.argv[1]; apply_ = '--apply' in sys.argv; verbose = '--verbose' in sys.argv
d = f'{os.environ.get("TW_ROOT", R)}/bgdmodules/libmod_{mod}'
rd = lambda p: open(p, encoding='latin-1').read()
wrap = rd(f'{d}/libmod_{mod}.wrap.bgdn'); bgdn = rd(f'{d}/libmod_{mod}.bgdn')
exports = ''.join(rd(p) for p in glob.glob(f'{d}/*exports*.h'))
rettype = {m.group(2): m.group(1) for m in re.finditer(r'FUNC\(\s*"[^"]*"\s*,\s*"[^"]*"\s*,\s*(TYPE_\w+)\s*,\s*(\w+)\s*\)', exports)}
hbody = {m.group(1): m.group(2) for m in re.finditer(r'@helper (\w+)\n(.*?)\n@end\n?', wrap, re.S)}
sigs = {}                                                      # wrap -> firma (la primera que aparece)
for l in bgdn.split('\n'):
    m = re.match(r'^(\S+)\s+(\S+)\s*:\s*@wrap (\w+)\s*$', l)
    if m: sigs.setdefault(m.group(3), set()).add(m.group(2))
CT = {'D': 'double', 'F': 'float', 'S': 'const char *'}
used_names = set(re.findall(r'\bbgdn_\w+', wrap + bgdn))
memo = {}; stack = []

def convert(wname):
    if wname in memo: return memo[wname]
    if wname in stack: return None, 'recursion'
    stack.append(wname)
    try: r = _convert(wname)
    finally: stack.pop()
    memo[wname] = r; return r

def _convert(wname):
    full = 'bgdn_w_' + wname
    b = hbody.get(full)
    if b is None: return None, 'no esta el helper'
    ss = sigs.get(wname)
    if not ss or len(ss) != 1: return None, 'firmas distintas para el mismo wrap'
    sig = next(iter(ss))
    rt = rettype.get(wname, 'TYPE_INT')
    if rt == 'TYPE_STRING': return None, 'devuelve cadena'
    m = re.search(r'static inline int64_t %s\s*\(\s*INSTANCE ?\* ?my, int64_t ?\* ?params ?\)\s*\{' % full, b)
    if not m: return None, 'forma de cabecera no reconocida'
    pre = b[:m.start()]; body = b[m.end():]
    body = body[:body.rindex('}')]
    types = [] if sig == '-' else list(sig); n = len(types)
    keep = []
    for ln in pre.split('\n'):                     # antes de la funcion: #define/#undef (los de D y RET_D se expanden) y declaraciones adelantadas
        if not ln.strip() or re.match(r'#(define|undef)\s+(D|RET_D)\b', ln): continue
        if re.match(r'#(define|undef)\b', ln): keep.append(re.sub(r'params\[\s*(\w+)\s*\]', r'p##\1', ln)); continue
        if re.match(r'static inline [^{}]*\);\s*$', ln): keep.append(ln); continue
        return None, 'codigo previo a la funcion'
    # llamadas a otros @wrap: bgdn_w_x( my, params ) -> bgdn_x( [my,] params[o], ... )
    bad = []
    def call(mm):
        cw = mm.group(1)[len('bgdn_w_'):]; first = mm.group(2).strip(); arr = mm.group(3).strip()
        cr, why = convert(cw)
        if cr is None: bad.append('llama a %s (%s)' % (cw, why)); return mm.group(0)
        off = 0
        if arr.startswith('&'): off = int(re.search(r'\d+', arr).group())
        elif arr == 'NULL':
            if cr['n']: bad.append('llama a %s con NULL' % cw)
        elif arr != 'params': bad.append('llamada rara a ' + cw)
        args = ([first] if cr['uses_my'] else []) + ['params[ %d ]' % (off + i) for i in range(cr['n'])]
        return '%s( %s )' % (cr['nm'], ', '.join(args))
    body = re.sub(r'(bgdn_w_\w+)\(\s*([^,()]+?)\s*,\s*(&\s*params\[\s*\d+\s*\]|params|NULL)\s*\)', call, body)
    if bad: return None, '; '.join(bad)
    uses_my = bool(re.search(r'\bmy\b', body))
    def ptype(k): return CT.get(types[k], 'int64_t')
    raw_array = bool(re.search(r'&\s*params\b|\bparams\s*[,)]', body))         # `params` como array: fallback con array local
    if raw_array and 'S' in types: return None, 'pasa params como array y tiene cadenas'
    for mm in re.finditer(r'\bD\(\s*(\d+)\s*\)', body):                  # D(k) solo sobre parametros D
        if int(mm.group(1)) >= n or types[int(mm.group(1))] != 'D': return None, 'D(%s) sobre un parametro que no es D' % mm.group(1)
    for mm in re.finditer(r'\*\s*\(\s*(float|double) ?\* ?\)\s*\(?\s*(?:intptr_t\)?\s*)?&\s*params\[\s*(\d+)\s*\]', body):
        k = int(mm.group(2))
        if k >= n or types[k] != ('F' if mm.group(1) == 'float' else 'D'): return None, 'lectura %s sobre un parametro que no es %s' % (mm.group(1), mm.group(1))
    if not raw_array:
        body = re.sub(r'D\(\s*(\d+)\s*\)', lambda mm: 'p%s' % mm.group(1), body)
        for k, t in enumerate(types):
            if t == 'S':
                body = re.sub(r'(?:\(\s*(?:const )?char ?\* ?\)\s*)?string_get\(\s*params\[\s*%d\s*\]\s*\)' % k, 'p%d' % k, body)
                body = re.sub(r'string_discard\(\s*params\[\s*%d\s*\]\s*\)\s*;' % k, '', body)
            if t == 'F': body = re.sub(r'\*\s*\(\s*float ?\* ?\)\s*\(?\s*(?:intptr_t\)?\s*)?&\s*params\[\s*%d\s*\]' % k, 'p%d' % k, body)
            if t == 'D': body = re.sub(r'\*\s*\(\s*double ?\* ?\)\s*&\s*params\[\s*%d\s*\]' % k, 'p%d' % k, body)
        body = re.sub(r'params\[\s*(\d+)\s*\]', lambda mm: 'p' + mm.group(1), body)
        if re.search(r'\bparams\b', body): return None, 'queda un uso de params'
        ks = [int(x) for x in re.findall(r'\bp(\d+)\b', body)]
        if ks and max(ks) >= n: return None, 'usa mas parametros (%d) que la firma (%d)' % (max(ks) + 1, n)
    else:
        for k, t in enumerate(types):
            if t in 'DF': return None, 'pasa params como array y tiene double/float'
        mx = max([int(x) for x in re.findall(r'params\[\s*(\d+)\s*\]', body)] + [-1]) + 1
        if mx > n: return None, 'usa mas parametros (%d) que la firma (%d)' % (mx, n)
        body = re.sub(r'D\(\s*(\d+)\s*\)', lambda mm: '(*(double*)&params[%s])' % mm.group(1), body)
        body = '\n    int64_t params[%d] = { %s };' % (max(n, 1), ', '.join('p%d' % k for k in range(n)) or '0') + body
    # retorno
    if rt in ('TYPE_DOUBLE', 'TYPE_FLOAT'):
        ct = 'double' if rt == 'TYPE_DOUBLE' else 'float'
        nret = len(re.findall(r'\breturn\b|RET_D\(', body))
        for pat, rep in ((r'RET_D\(', 'return/*T*/ ('),
                         (r'return\s*\*\s*\(\s*\(?\s*int64_t ?\* ?\)\s*&\s*(\w+)\s*\)?\s*;', r'return/*T*/ \1;'),
                         (r'return(\s+bgdn_gfx___get_distance\()', r'return/*T*/\1'),
                         (r'return\s+bgdn_gfx_float_slot\(\s*(.*?)\s*\)\s*;', r'return/*T*/ ( \1 );'),
                         (r'return\s+bgdn_(?:bits|fb)\(\s*(.*?)\s*\)\s*;', r'return/*T*/ ( \1 );')):
            body = re.sub(pat, rep, body, flags=re.S)
        if len(re.findall(r'return/\*T\*/', body)) != nret: return None, 'retornos mezclados (%s)' % rt
        body = body.replace('return/*T*/', 'return')
    else: ct = 'int64_t'
    plist = (['INSTANCE * my'] if uses_my else []) + ['%s p%d' % (ptype(k), k) for k in range(n)]
    nm = 'bgdn_' + re.sub(r'^libmod_', '', wname)
    while nm in used_names: nm += '_c'
    used_names.add(nm)
    defs = [k for k in keep if k.startswith('#define') or k.startswith('static')]; undefs = [k for k in keep if k.startswith('#undef')]
    fn = '\n'.join(defs + ['static inline %s %s( %s ) {%s}' % (ct, nm, ', '.join(plist) or 'void', body)] + undefs)
    args = (['me'] if uses_my else []) + [('$s%d' if types[k] == 'S' else '$%d') % k for k in range(n)]
    return {'nm': nm, 'fn': fn, 'uses_my': uses_my, 'n': n, 'tpl': '%s( %s )' % (nm, ', '.join(args))}, None

lines = bgdn.split('\n'); done = {}; ok = 0; bad = {}
for i, l in enumerate(lines):
    m = re.match(r'^(\S+)(\s+)(\S+)(\s*:\s*)@wrap (\w+)\s*$', l)
    if not m: continue
    name, sp, sig, colon, w = m.groups()
    r, why = convert(w)
    if r is None: bad[name + ' ' + sig] = why; continue
    done[w] = r; lines[i] = name + sp + sig + colon + r['tpl']; ok += 1
    if verbose: print(r['tpl'])
print(f'-- {mod}: convertidas {ok}; manuales {len(bad)}')
for k, v in sorted(bad.items()): print('   MANUAL', k, '->', v)
if apply_ and ok:
    out = '\n'.join(lines)
    block = '\n'.join('@helper %s\n%s\n@end\n' % (r['nm'], r['fn']) for r in done.values())
    first = re.search(r'^[A-Z_0-9]+\s+\S+\s*:\s', out, re.M)
    out = out[:first.start()] + '# --- funciones con firma C (convertidas de los @wrap por typed_wraps.py) ---\n' + block + '\n' + out[first.start():]
    # el resto de textos que llamaban a los envoltorios convertidos: bgdn_w_x( a, NULL|params ) -> bgdn_x( ... )
    def fix(text):
        def call(mm):
            cw = mm.group(1)[len('bgdn_w_'):]
            if cw not in done: return mm.group(0)
            r = done[cw]; first_ = mm.group(2).strip(); arr = mm.group(3).strip()
            if arr == 'NULL' and r['n'] == 0: return '%s( %s )' % (r['nm'], first_ if r['uses_my'] else '')
            return mm.group(0)
        return re.sub(r'(bgdn_w_\w+)\(\s*([^,()]+?)\s*,\s*(NULL|params)\s*\)', call, text)
    out = fix(out); t = fix(wrap)
    for w in done:
        full = 'bgdn_w_' + w
        if not re.search(r'@wrap %s\b' % w, out) and not re.search(r'\b%s\b' % full, out.replace('@helper ' + full, '')) and not re.search(r'\b%s\b' % full, re.sub(r'@helper %s\n.*?\n@end' % full, '', t, flags=re.S)):
            t = re.sub(r'@helper %s\n.*?\n@end\n\n?' % full, '', t, flags=re.S)
    open(f'{d}/libmod_{mod}.bgdn', 'w', encoding='latin-1').write(out)
    open(f'{d}/libmod_{mod}.wrap.bgdn', 'w', encoding='latin-1').write(t)
