#!/usr/bin/env python3
"""Convierte los @wrap que son una capa fina sobre una funcion del core en plantillas directas del .bgdn.
Uso: thin_wraps.py <modulo> [--apply]     (modulo: misc, gfx, sound, input, net...)
Acepta SOLO este patron (cuerpo de una funcion bgdn_w_*): locales `const char * x = string_get( params[k] )`, UNA llamada (con `T r = CALL;` o `return CALL;`),
`string_discard( params[k] )` y `return r;` / `return CONST;` tras una llamada void. Sin `my`, estado, globales, cadenas devueltas, double/float ni funciones del modulo.
En la plantilla `string_get( params[k] )` -> `$sk` y `params[k]` -> `$k` (el backend descarta solo los parametros S tras la llamada)."""
import re, sys, os
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
mod = sys.argv[1]; apply_ = '--apply' in sys.argv
d = f'{R}/bgdmodules/libmod_{mod}'
wrap = open(f'{d}/libmod_{mod}.wrap.bgdn', encoding='latin-1').read()
bgdn = open(f'{d}/libmod_{mod}.bgdn', encoding='latin-1').read()
funcs = dict(re.findall(r'@helper (bgdn_w_\w+)\n(.*?)\n@end', wrap, re.S))
BAD = re.compile(r'\bmy\b|bgdn_(?!w_)|\bstatic\b(?! inline int64_t bgdn_w_)|GLO|\$glo|string_(new|use|newa|itoa|ftoa|concat)|appexepath|\bfree\b|libmod_|\bD\(|RET_D|\bF\(|double|float|#define|\bif\b|\bfor\b|\bwhile\b|\{[^}]*\{')
out = {}
def convert(name, body):
    m = re.match(r'static inline int64_t %s\( INSTANCE ?\* ?my, int64_t ?\* ?params ?\) \{(.*)\}\s*$' % name, body, re.S)
    if not m: return None
    inner = m.group(1)
    if BAD.search(inner): return None
    stm = [x.strip() for x in inner.replace('\n', ' ').split(';') if x.strip()]
    locs = {}; call = None; rv = None; ret = None
    for x in stm:
        if re.fullmatch(r'string_discard\(\s*params\[\s*\d+\s*\]\s*\)', x): continue
        mm = re.fullmatch(r'(?:const )?char ?\* ?(\w+) ?= ?\( ?(?:const )?char ?\* ?\) ?string_get\( ?params\[ ?(\d+) ?\] ?\)|(?:const )?char ?\* ?(\w+) ?= ?string_get\( ?params\[ ?(\d+) ?\] ?\)', x)
        if mm:
            locs[mm.group(1) or mm.group(3)] = '$s' + (mm.group(2) or mm.group(4)); continue
        mm = re.fullmatch(r'(?:int64_t|int) (\w+) ?= ?(.+)', x)
        if mm and call is None: rv = mm.group(1); call = mm.group(2); continue
        mm = re.fullmatch(r'return ?(.+)', x)
        if mm:
            e = mm.group(1).strip()
            if rv and re.fullmatch(r'\(? ?%s ?\)?' % rv, e): ret = rv
            elif call is None: call = e; ret = 'call'
            elif re.fullmatch(r'-?\d+', e): ret = e
            else: return None
            continue
        if call is None and re.match(r'[\w]+ ?\(', x): call = x; rv = None; continue
        return None
    if call is None or ret is None: return None
    if re.search(r'params\[ ?\d\d', call + ' '.join(locs.values())): return None      # el backend solo expande $0..$9
    for k, v in locs.items(): call = re.sub(r'\b%s\b' % k, v, call)
    call = re.sub(r'string_get\( ?params\[ ?(\d+) ?\] ?\)', r'$s\1', call)
    call = re.sub(r'params\[ ?(\d+) ?\]', r'$\1', call)
    if re.search(r'\bparams\b|string_get', call): return None
    call = re.sub(r'\s+', ' ', call).strip()
    while call.startswith('(') and call.endswith(')') and re.fullmatch(r'\( ?[^()]*(\([^()]*\)[^()]*)*\)', call): call = call[1:-1].strip()
    if rv is None and ret not in ('call',): call = '( %s, %s )' % (call, ret)      # llamada void + return constante
    return call
EXCLUDE = re.compile(r'mem_(alloc|calloc|realloc)$')      # su comportamiento va a cambiar (calloc del lenguaje): se tocara una sola vez, en el core
res = {}
for n, b in funcs.items():
    t = None if EXCLUDE.search(n) else convert(n, b)
    if t: res[n[len('bgdn_w_'):]] = t
lines = bgdn.split('\n'); n_conv = 0
for i, l in enumerate(lines):
    m = re.match(r'^(\S+\s+\S+\s*:\s*)@wrap (\w+)\s*$', l)
    if m and m.group(2) in res:
        n_conv += 1
        print(f'{m.group(2)}: {res[m.group(2)]}')
        lines[i] = m.group(1) + res[m.group(2)]
print(f'-- convertibles: {n_conv} de {sum(1 for l in lines if "@wrap" in l) + n_conv}')
if apply_: open(f'{d}/libmod_{mod}.bgdn', 'w', encoding='latin-1').write('\n'.join(lines))
