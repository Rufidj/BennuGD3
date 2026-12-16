#!/usr/bin/env python3
"""Uso: why.py <simbolo> ...  Dice por que un envoltorio de modulo sigue sin copiarse (que identificador no se resuelve)."""
import re, sys, os
root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
os.chdir(root)
for sym in sys.argv[1:]:
    mod = 'libmod_misc' if sym.startswith('modstring') else 'libmod_' + sym.split('_')[1]
    sys.argv = ['x', 'bgdmodules/' + mod, os.environ.get('BGD_BUILD') or 'build/linux-gnu']
    g = {'__file__': os.path.abspath('scripts/bgd3/native/gen_wrappers.py')}
    exec(open('scripts/bgd3/native/gen_wrappers.py').read().split("bg = d + '/' + mod")[0], g)
    h = g['build_helper'](sym)
    if not h: print(sym, ': sin cuerpo'); continue
    r = g['resolve'](sym, h)
    if r: print(sym, ': OK'); continue
    wrapper, deps = h, {}
    for _ in range(60):
        order = g['toposort'](deps)
        ok, err = g['compile_errors']('\n'.join(deps[k] for k in order) + '\n' + wrapper)
        if ok: break
        miss = None
        for ln in err.split('\n'):
            mm = re.search(r"implicit declaration of function '(\w+)'|'(\w+)' undeclared|unknown type name '(\w+)'", ln)
            if mm: miss = next(x for x in mm.groups() if x); break
        if not miss: print(sym, ': otro:', [l for l in err.split('\n') if 'error' in l][:2]); break
        if miss.startswith('libmod_') and g['build_helper'](miss):
            new = 'bgdn_w_' + miss; wrapper = g['rename'](wrapper, miss, new); deps[new] = g['build_helper'](miss); continue
        rr = g['find_macro'](miss) or g['find_def'](miss)
        if not rr or 'fixup' in miss: print(sym, ': sin definicion:', miss); break
        text, t, at = rr; new = 'bgdn_x_' + miss
        wrapper = g['rename'](wrapper, miss, new)
        for k in list(deps): deps[k] = g['rename'](deps[k], miss, new)
        deps[new] = g['rename'](text if text.startswith('#define') else g['rewrite_vars'](g['with_macros'](text, t, at)), miss, new)
