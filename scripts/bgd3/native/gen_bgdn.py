#!/usr/bin/env python3
"""Genera el manifiesto nativo (<modulo>.bgdn) a partir de las tablas FUNC y de los envoltorios del modulo.
Uso: gen_bgdn.py <dir del modulo, p. ej. bgdmodules/libmod_gfx> [salida.bgdn]
Una funcion pasa a plantilla (`NOMBRE FIRMA : expresion C`) solo si su envoltorio es un unico `return f(params[0], params[1], ...);`
con parametros enteros en orden (o un literal numerico) y `f` fuera del modulo (core). El resto queda `: @pending <simbolo del envoltorio>`.
Las lineas ya escritas a mano (sin `@pending`) de un .bgdn existente se conservan."""
import re, sys, glob, os
d = sys.argv[1].rstrip('/'); mod = os.path.basename(d)
out = sys.argv[2] if len(sys.argv) > 2 else os.path.join(d, mod + '.bgdn')
rd = lambda f: open(f, encoding='latin-1').read()
exp = [f for f in glob.glob(d + '/*exports.h')]
text = '\n'.join(rd(f) for f in sorted(glob.glob(d + '/*.c') + glob.glob(d + '/*.h')))
funcs = []
for f in exp:
    for ln in rd(f).split('\n'):
        m = re.match(r'\s*FUNC\(\s*"([^"]*)"\s*,\s*"([^"]*)"\s*,\s*(\w+)\s*,\s*(\w+)\s*\)', ln)
        if m: funcs.append(m.groups())
def body(sym):
    m = re.search(r'\b' + re.escape(sym) + r'\s*\(\s*INSTANCE\s*\*\s*\w+\s*,\s*int64_t\s*\*\s*\w+\s*\)\s*\{', text)
    if not m: return None
    i, dp = m.end(), 1
    while dp and i < len(text):
        dp += (text[i] == '{') - (text[i] == '}'); i += 1
    b = text[m.end():i - 1]
    b = re.sub(r'/\*.*?\*/', '', b, flags=re.S); return re.sub(r'//[^\n]*', '', b).strip()
def template(name, sig, typ, sym):
    if typ not in ('TYPE_INT', 'TYPE_DWORD', 'TYPE_QWORD') or not re.fullmatch(r'[IB]*', sig): return None
    b = body(sym)
    if not b: return None
    m = re.fullmatch(r'return\s+(\w+)\s*\(([^;]*)\)\s*;', b, flags=re.S)
    if not m or m.group(1).startswith('libmod_') or m.group(1) in text.split(sym)[0].split('static')[-1:]: return None
    args = [a.strip() for a in m.group(2).split(',')] if m.group(2).strip() else []
    used = []
    for a in args:
        p = re.fullmatch(r'params\[(\d+)\]', a)
        if p: used.append(int(p.group(1)))
        elif not re.fullmatch(r'-?\d+', a): return None
    if used != list(range(len(used))) or len(used) != len(sig): return None
    return '%s(%s)' % (m.group(1), ', '.join('$' + a[7:-1] if a.startswith('params') else a for a in args))
old = {}; keep = []
if os.path.exists(out):
    txt = open(out, encoding='utf-8').read()
    keep = re.findall(r'@helper .*?\n@end\n', txt, flags=re.S)
    for ln in open(out, encoding='utf-8'):
        m = re.match(r'(\S+)\s+(\S*)\s*:\s*(.*)', ln)
        if m and not m.group(3).startswith('@pending'): old[(m.group(1), m.group(2))] = ln.rstrip('\n')
nc = npend = nman = 0; lines = []
for name, sig, typ, sym in funcs:
    k = (name, sig)
    if k in old: lines.append(old[k]); nman += 1; continue
    t = template(name, sig, typ, sym)
    if t: lines.append('%-26s %-24s : %s' % (name, sig or '-', t)); nc += 1
    else: lines.append('%-26s %-24s : @pending %s' % (name, sig or '-', sym)); npend += 1
hdr = ['# %s.bgdn - manifiesto de traduccion nativa (formato: docs/bgd3/NATIVE.md)' % mod,
       '# Generado por scripts/bgd3/native/gen_bgdn.py; las lineas con plantilla escritas a mano se conservan al regenerar.',
       '@include <bgdcore/bgdcore.h>', ''] + [h for h in keep for h in (h.rstrip('\n'), '')]
open(out, 'w', encoding='utf-8').write('\n'.join(hdr + lines) + '\n')
print('%s: %d funciones, %d plantilla generada, %d a mano conservadas, %d @pending' % (mod, len(funcs), nc, nman, npend))
