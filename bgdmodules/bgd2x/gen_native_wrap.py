#!/usr/bin/env python3
"""Para un modulo de bgd2x: genera <out>/<mod>_native_wrap.c (el .c de los envoltorios compilado con BGDN_NATIVE + un punto de
entrada publico `bgdn_w_<envoltorio>` por funcion) y <out>/<mod>.bgdn (cada funcion por @wrap; @init/@fini si el modulo los tiene).
Uso: gen_native_wrap.py <libmod_x> <exports.h> <envoltorios.c> <carpeta de salida> <libreria nativa (sin lib ni .so)>"""
import os, re, sys
mod, exph, wrapc, out, lib = sys.argv[1:6]
os.makedirs(out, exist_ok=True)
exp = open(exph, encoding='latin-1').read()
t = exp[exp.index('functions_exports'):]
t = t[:t.index('};')]
t = re.sub(r'/\*.*?\*/', '', t, flags=re.S); t = re.sub(r'//[^\n]*', '', t)
funcs = re.findall(r'FUNC\(\s*"([A-Z_0-9]+)"\s*,\s*"([A-Z]*)"\s*,\s*(\w+)\s*,\s*(\w+)\s*\)', t)
syms = sorted({f[3] for f in funcs})
src = open(wrapc, encoding='latin-1').read()
has_init = 'module_initialize' in src
has_fini = 'module_finalize' in src
hooks = []
m = re.search(r'handler_hooks\s*\)\s*\[\]\s*=\s*\{(.*?)\};', exp, flags=re.S)
if m: hooks = re.findall(r'\{\s*(-?\d+)\s*,\s*(\w+)\s*\}', m.group(1))
with open(os.path.join(out, mod + '_native_wrap.c'), 'w') as f:
    f.write('/* generado por bgdmodules/bgd2x/gen_native_wrap.py: no editar */\n#ifndef BGDN_NATIVE\n#define BGDN_NATIVE 1\n#endif\n')
    f.write('#include "%s"\n\n' % os.path.abspath(wrapc))
    for s in syms:
        f.write('int64_t bgdn_w_%s( bgc_instance * me, int64_t * p ) { return %s( me, p ); }\n' % (s, s))
with open(os.path.join(out, mod + '.bgdn'), 'w') as f:
    f.write('# %s.bgdn - generado por bgdmodules/bgd2x/gen_native_wrap.py: no editar\n' % mod)
    f.write('# El codigo esta en lib%s (junto a bgd3c); cada funcion llama al mismo envoltorio que usa bgd3i.\n' % lib)
    f.write('@libdir ${DIR}/..\n@lib %s\n@ldflags[!windows] -Wl,-rpath,${DIR}/..\n\n' % lib)
    # directivas propias del modulo: lineas '@bgdn <directiva>' en su codigo (p. ej. '@bgdn @ldflags -Wl,--wrap=...')
    for d in re.findall(r'@bgdn\s+(@[^\n]*?)\s*$', src, flags=re.M):
        f.write(d + '\n')
    if has_init: f.write('@init\n    { void %s_module_initialize( void ); %s_module_initialize(); }\n@end\n\n' % (mod, mod))
    if has_fini: f.write('@fini\n    { void %s_module_finalize( void ); %s_module_finalize(); }\n@end\n\n' % (mod, mod))
    for prio, fn in [h for h in hooks if h[1] != 'NULL']:
        f.write('@helper %s\nvoid %s( void );\n@end\n@hook %s %s()\n\n' % (fn, fn, prio, fn))
    for s in syms:
        f.write('@helper bgdn_w_%s\nint64_t bgdn_w_%s( bgc_instance * me, int64_t * p );\n@end\n' % (s, s))
    f.write('\n')
    for name, sig, _t, s in funcs:
        f.write('%-30s %-10s : @wrap %s\n' % (name, sig or '-', s))
print('%s: %d funciones' % (mod, len(funcs)))
