#!/usr/bin/env python3
"""Copia, tal cual, los envoltorios de un modulo (f(INSTANCE *my, int64_t *params)) a bloques @helper de <modulo>.wrap.bgdn y marca en
<modulo>.bgdn las funciones `@pending` cuyo envoltorio compila contra libbgdcore sin el modulo (`NOMBRE FIRMA : @wrap simbolo`).
Los que no compilan (usan locales del proceso, funciones o datos internos del modulo...) se quedan `@pending`.
Uso: gen_wrappers.py <dir del modulo> <dir de build con bgdcore/include/config>."""
import re, sys, os, glob, subprocess, tempfile
d = sys.argv[1].rstrip('/'); build = sys.argv[2]; mod = os.path.basename(d)
root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
srcs = {f: open(f, encoding='latin-1').read() for f in sorted(glob.glob(d + '/*.c'))}
KNOWN = {'__ANDROID__': False, 'ENABLE_MULTIDRAW': True}        # condiciones de plataforma que se resuelven al copiar (el C generado es para escritorio)

def resolve_platform(text):
    out, stack = [], []                   # stack: (conocido, activo)
    for ln in text.split('\n'):
        m = re.match(r'\s*#\s*(ifdef|ifndef|if|else|endif)\b\s*(!?)\s*(\w*)\s*$', ln) or re.match(r'\s*#\s*(ifdef|ifndef|if|else|endif)\b()\s*(\w*)', ln)
        if m:
            kw, neg, nm = m.groups()
            if kw == 'if':
                if nm in KNOWN and m.re.pattern.endswith('$'):
                    v = KNOWN[nm] != bool(neg); stack.append((True, v)); continue
                stack.append((False, True))
            if kw in ('ifdef', 'ifndef'):
                if nm in KNOWN:
                    v = KNOWN[nm] if kw == 'ifdef' else not KNOWN[nm]; stack.append((True, v)); continue
                stack.append((False, True))
            elif kw == 'else' and stack:
                k, a = stack[-1]
                if k: stack[-1] = (k, not a); continue
            elif kw == 'endif' and stack:
                k, a = stack.pop()
                if k: continue
        if all(a for k, a in stack if k): out.append(ln)
    return '\n'.join(out)

hdrs = {f: open(f, encoding='latin-1').read() for f in sorted(glob.glob(d + '/*.h'))}
short = mod.replace('libmod_', '')
cfg = subprocess.check_output(['find', build, '-name', 'config.h', '-path', '*bgdcore*']).decode().split()[0]
cache = open(os.path.join(build, 'CMakeCache.txt')).read() if os.path.exists(os.path.join(build, 'CMakeCache.txt')) else ''
backend = ['-DUSE_SDL2=1'] if re.search(r'USE_SDL2:\w+=(ON|1)', cache) and not re.search(r'USE_SDL2_GPU:\w+=(ON|1)', cache) else ['-DUSE_SDL2_GPU=1']
inc = backend + ['-DENABLE_MULTIDRAW=1', '-I' + root + '/bgdcore/include', '-I' + os.path.dirname(os.path.dirname(cfg))]
def split_args(a):
    res, dp, cur = [], 0, ''
    for c in a:
        if c in '([{': dp += 1
        if c in ')]}': dp -= 1
        if c == ',' and dp == 0: res.append(cur.strip()); cur = ''
        else: cur += c
    res.append(cur.strip()); return res

def expand_fn_macros(text):
    """Expande las invocaciones a nivel de fichero de macros function-like que generan funciones (int64_t libmod_...): el resultado se anade al final."""
    out = ''
    for m in re.finditer(r'^#define\s+(\w+)\(([^)]*)\)((?:[^\n]*\\\n)*[^\n]*)', text, flags=re.M):
        name, params, body = m.group(1), [x.strip() for x in m.group(2).split(',')], m.group(3)
        if 'int64_t' not in body or 'INSTANCE' not in body: continue
        body = body.replace('\\\n', '\n')
        for im in re.finditer(r'^' + name + r'\s*\(', text, flags=re.M):
            i, dp = im.end(), 1
            while dp and i < len(text): dp += (text[i] == '(') - (text[i] == ')'); i += 1
            args = split_args(text[im.end():i - 1])
            if len(args) != len(params): continue
            b = body
            for pn, av in zip(params, args): b = re.sub(r'\b' + re.escape(pn) + r'\b', lambda _m, av=av: av, b)
            b = re.sub(r'\s*##\s*', '', b)
            out += '\n' + b + '\n'
    return out

# codigo de la capa bgdrtm (no del modulo) que algunos envoltorios necesitan: se copia tambien como dependencia
EXTRA = {'libmod_misc': ['bgdapps/bgdrtm/varspace_file.c', 'bgdapps/include/varspace_file.h']}
for _x in EXTRA.get(mod, []):
    _p = os.path.join(root, _x)
    (srcs if _x.endswith('.c') else hdrs)[_p] = open(_p, encoding='latin-1').read()

for _f in list(srcs): srcs[_f] = resolve_platform(srcs[_f])
for _f in list(hdrs): hdrs[_f] = resolve_platform(hdrs[_f])
for _f in list(srcs): srcs[_f] += expand_fn_macros(srcs[_f])
includes = sorted({m for t in srcs.values() for m in re.findall(r'#include\s+(<bgdcore/[^>]+>)', t)} | set({'libmod_gfx': ['<bgdcore/gfx/drawobj.h>']}.get(mod, [])))

def macros_of(text, upto):
    """#define de nivel de fichero (una linea o con continuacion) anteriores a `upto`: nombre -> texto completo."""
    res = {}
    pre = text[:upto]
    for m in re.finditer(r'^#define\s+(\w+)[^\n]*(?:\\\n[^\n]*)*', pre, flags=re.M):
        res[m.group(1)] = m.group(0)
    return res

def func_text(text, sym):
    m = re.search(r'^(?:static\s+)?int64_t\s+' + re.escape(sym) + r'\s*\(\s*INSTANCE\s*\*\s*\w+\s*,\s*int64_t\s*\*\s*\w+\s*\)\s*\{', text, flags=re.M)
    if not m: return None
    i, dp = m.end(), 1
    while dp and i < len(text):
        c = text[i]
        if c == '"' or c == "'":                      # saltar literales
            q = c; i += 1
            while i < len(text) and text[i] != q:
                i += 2 if text[i] == '\\' else 1
        elif text.startswith('/*', i): i = text.index('*/', i) + 1
        elif text.startswith('//', i): i = text.index('\n', i)
        else: dp += (c == '{') - (c == '}')
        i += 1
    return m.start(), i

def enum_index(name):
    """posicion de `name` dentro de su enum en las cabeceras/fuentes del modulo."""
    for f, t in list(hdrs.items()) + list(srcs.items()):
        for m in re.finditer(r'enum\s*\w*\s*\{([^}]*)\}', t):
            idx = 0
            for item in re.sub(r'/\*.*?\*/|//[^\n]*', '', m.group(1), flags=re.S).split(','):
                item = item.strip()
                if not item: continue
                nm, _, val = item.partition('=')
                if val.strip().isdigit(): idx = int(val.strip())
                if nm.strip() == name: return idx
                idx += 1
    return None

def fixup_names(kind):
    for f, t in srcs.items():
        m = re.search(kind + r'_fixup\s*\)?\s*\[\s*\]\s*=\s*\{(.*?)\n\}\s*;', t, flags=re.S)
        if m: return [x for x in re.findall(r'\{\s*"([^"]*)"', m.group(1))]
    return []

CT = dict(QWORD='uint64_t', DWORD='uint32_t', WORD='uint16_t', BYTE='uint8_t', INT64='int64_t', INT32='int32_t', INT16='int16_t', INT8='int8_t',
          UINT64='uint64_t', UINT32='uint32_t', UINT16='uint16_t', UINT8='uint8_t', FLOAT='float', DOUBLE='double')

def rewrite_vars(text):
    """GLO*(mod, X) / LOC*(mod, my, X): el offset de la variable se resuelve al compilar el programa ($glo/$loc de bgdc)."""
    gl, lc = fixup_names('globals'), fixup_names('locals')
    def sub(m):
        kind, ty, args = m.group(1), m.group(2), [a.strip() for a in m.group(3).split(',')]
        if kind == 'GLO': name = args[1]; table = gl; base = 'bgdn_glo'
        else:             name = args[2]; table = lc; base = '(uint8_t *)( ' + args[1] + ' )->h'
        i = enum_index(name)
        if i is None or i >= len(table): return m.group(0)
        tok = ('$glo(' if kind == 'GLO' else '$loc(') + table[i] + ')'
        addr = '( ' + base + ' + ' + tok + ' )'
        return addr if ty == 'ADDR' else '(*(' + CT[ty] + ' *)' + addr + ')'
    return re.sub(r'\b(GLO|LOC)(ADDR|' + '|'.join(CT) + r')\s*\(([^()]*(?:\([^()]*\)[^()]*)*)\)', sub, text)

REWRITES = [
    (r'\bsystem_paused\s*=\s*[01]\s*;', ''),                       # lo fija bgc_pause_all/bgc_resume_all
    (r'(?m)^(\s*)string_concat\(\s*(\w+)\s*,', r'\1\2 = string_concat( \2,'),   # en BGD concatena sobre el propio id; en nativo devuelve la cadena nueva
    (r'string_get\(\s*\*\(\s*int\s*\*\s*\)', 'string_get( *( int64_t * )'),      # ids de cadena: en nativo son punteros de 64 bits
    (r'SDL_Log\([^;]*\);', ''),                                  # trazas de SDL del modulo
    (r'\b(dh)->path\b', r'bgc_dir_path( \1 )'),      # __DIR_ST->path (estructura opaca en el core)   # (regex, sustitucion): globales del interprete -> core
    (r'exit_value\s*=\s*([^;]+);\s*must_exit\s*=\s*1\s*;', r'bgc_quit( \1 );'),
]

def build_helper(sym):
    for f, t in srcs.items():
        r = func_text(t, sym)
        if not r: continue
        body = t[r[0]:r[1]]
        body = re.sub(r'^(?:static\s+)?int64_t\s+' + re.escape(sym), 'static inline int64_t bgdn_w_' + sym, body, count=1)
        mac = macros_of(t, r[0]); used = []
        todo = [body]
        while todo:
            txt = todo.pop()
            for n, mt in mac.items():
                if n not in used and re.search(r'\b' + n + r'\b', txt): used.append(n); todo.append(mt)
        pre = '\n'.join(mac[n] for n in used); post = '\n'.join('#undef ' + n for n in used)
        res = (pre + '\n' if pre else '') + body + ('\n' + post if post else '')
        for rx, rp in REWRITES: res = re.sub(rx, rp, res)
        res = rewrite_vars(res)
        return res
    return None

def compile_errors(text):
    text = re.sub(r'\$(?:glo|loc)\([^)]*\)', '0', text)        # los offsets los resuelve bgdc al compilar el programa
    src = '#include <bgdcore/native_compat.h>\n' + ''.join('#include %s\n' % i for i in includes) + 'extern uint8_t bgdn_glo[];\n' + text + '\n'
    with tempfile.NamedTemporaryFile('w', suffix='.c', delete=False, dir=os.path.join(root, 'tmp')) as f:
        f.write(src); name = f.name
    try:
        r = subprocess.run(['gcc', '-fsyntax-only', '-w', '-Werror=implicit-function-declaration', '-Werror=incompatible-pointer-types', '-Werror=return-type'] + inc + [name],
                           capture_output=True, text=True, env=dict(os.environ, LC_ALL='C'))
        return r.returncode == 0, r.stderr
    finally: os.unlink(name)

def compiles(text): return compile_errors(text)[0]

# ---- dependencias: lo que un envoltorio necesita del modulo se copia como @helper propio, con prefijo del modulo ----------
def balanced(text, i):
    """indice tras la llave que cierra la que se abre en text[i-1]"""
    dp = 1
    while dp and i < len(text):
        c = text[i]
        if c == '"' or c == "'":
            q = c; i += 1
            while i < len(text) and text[i] != q: i += 2 if text[i] == '\\' else 1
        elif text.startswith('/*', i): i = text.index('*/', i) + 1
        elif text.startswith('//', i): i = text.index('\n', i)
        else: dp += (c == '{') - (c == '}')
        i += 1
    return i

def find_def(name):
    """(texto, fichero_texto, posicion) de la definicion de `name` en el modulo: funcion, variable, typedef/struct. None si no esta."""
    n = re.escape(name)
    for f, t in list(srcs.items()) + list(hdrs.items()):
        m = re.search(r'^(?!typedef)(?:static\s+|inline\s+|extern\s+)*[A-Za-z_][\w\s\*]*?[\s\*]' + n + r'\s*\([^;{}]*\)\s*\{', t, flags=re.M)
        if m and not re.search(r'\(\s*INSTANCE\s*\*\s*\w+\s*,\s*int64_t\s*\*\s*\w+\s*\)', m.group(0)):
            return t[m.start():balanced(t, m.end())], t, m.start()
        m = re.search(r'^typedef\s+(?:struct|union|enum)\s*\w*\s*\{', t, flags=re.M)
        for m in re.finditer(r'^typedef\s+(?:struct|union|enum)\s*\w*\s*\{', t, flags=re.M):
            e = balanced(t, m.end()); tail = re.match(r'\s*(\w+)\s*;', t[e:])
            if tail and tail.group(1) == name: return t[m.start():e + tail.end()], t, m.start()
        m = re.search(r'^typedef\s[^;{}]*\b' + n + r'\s*;', t, flags=re.M)
        if m: return m.group(0), t, m.start()
        m = re.search(r'^(?:static\s+|const\s+|extern\s+)*[A-Za-z_][\w\s\*]*?[\s\*]' + n + r'\s*(?:\[[^\]]*\])*\s*(?:=[^;]*)?;', t, flags=re.M)
        if m and '(' not in m.group(0).split('=')[0] and not m.group(0).lstrip().startswith('extern'): return m.group(0), t, m.start()
    return None

def find_macro(name):
    for f, t in list(srcs.items()) + list(hdrs.items()):
        m = re.search(r'^#define\s+' + re.escape(name) + r'\b[^\n]*(?:\\\n[^\n]*)*', t, flags=re.M)
        if m: return m.group(0), t, m.start()
    return None

def rename(text, old, new):
    return re.sub(r'("(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\')|\b' + re.escape(old) + r'\b', lambda m: m.group(1) or new, text)

def with_macros(body, t, at):
    mac = macros_of(t, at); used = []; todo = [body]
    while todo:
        txt = todo.pop()
        for n, mt in mac.items():
            if n not in used and re.search(r'\b' + n + r'\b', txt): used.append(n); todo.append(mt)
    pre = '\n'.join(mac[n] for n in used); post = '\n'.join('#undef ' + n for n in used)
    return (pre + '\n' if pre else '') + body + ('\n' + post if post else '')

def proto_of(name, text):
    m = re.search(r'((?:static\s+|inline\s+)*[A-Za-z_][\w\s\*]*?[\s\*]' + re.escape(name) + r'\s*\([^;{}]*\))\s*\{', text)
    return m.group(1) + ';' if m else None

def add_protos(deps):
    """A cada dependencia le antepone los prototipos de las demas funciones que nombra (recursion mutua)."""
    protos = {k: proto_of(k, t) for k, t in deps.items()}
    out = {}
    for k, t in deps.items():
        pre = [protos[o] for o in deps if o != k and protos.get(o) and re.search(r'\b' + re.escape(o) + r'\b', t) and protos[o] not in t]
        out[k] = ('\n'.join(pre) + '\n' if pre else '') + t
    return out

def resolve(sym, helper_text):
    """Devuelve (texto_del_envoltorio, {nombre_helper: texto}) con las dependencias copiadas, o None si alguna no se puede."""
    wrapper = helper_text; deps = {}; ren = {}
    for _ in range(60):
        order = toposort(deps)
        pd = add_protos(deps)
        ok, err = compile_errors('\n'.join(pd[k] for k in order) + '\n' + wrapper)
        if ok: return wrapper, deps, order
        miss = None
        for ln in err.split('\n'):
            m = re.search(r"implicit declaration of function '(\w+)'|'(\w+)' undeclared|unknown type name '(\w+)'", ln)
            if m: miss = next(g for g in m.groups() if g); break
        if not miss: return None
        if miss.startswith('libmod_') and build_helper(miss):          # otro envoltorio del modulo: se usa su copia
            new = 'bgdn_w_' + miss
            wrapper = rename(wrapper, miss, new)
            for k in list(deps): deps[k] = rename(deps[k], miss, new)
            deps[new] = build_helper(miss)
            continue
        if 'fixup' in miss: return None                       # tablas que rellena el interprete al cargar el modulo: no existen en el C generado
        r = find_macro(miss) or find_def(miss)
        if not r or 'fixup' in r[0]: return None
        text, t, at = r
        new = 'bgdn_' + short + '_' + miss
        body = text if text.startswith('#define') else rewrite_vars(with_macros(text, t, at))
        if not text.startswith('#define'):
            for rx, rp in REWRITES: body = re.sub(rx, rp, body)
        wrapper = rename(wrapper, miss, new)
        for k in list(deps): deps[k] = rename(deps[k], miss, new)
        ren[miss] = new
        for o, nw in ren.items(): body = rename(body, o, nw)
        deps[new] = body
    return None

def toposort(deps):
    order = []; seen = set()
    def visit(k):
        if k in seen: return
        seen.add(k)
        for o in deps:
            if o != k and re.search(r'\b' + re.escape(o) + r'\b', deps[k]): visit(o)
        order.append(k)
    for k in deps: visit(k)
    return order

bg = d + '/' + mod + '.bgdn'
lines = open(bg, encoding='utf-8').read().split('\n')
helpers = []; depall = {}; done = fail = 0; out = []
for ln in lines:
    m = re.match(r'(\S+)\s+(\S+)\s*:\s*@(?:pending|wrap) (\w+)\s*$', ln)
    if not m: out.append(ln); continue
    name, sig, sym = m.groups()
    h = build_helper(sym)
    r = None
    if h:
        if compiles(h): r = (h, {}, [])
        else: r = resolve(sym, h)
    if r:
        h, deps, order = r
        for k in order:
            if k not in depall: depall[k] = deps[k]
        if not any(x[0] == sym for x in helpers): helpers.append((sym, h))
        out.append('%-26s %-24s : @wrap %s' % (name, sig, sym)); done += 1
    else:
        out.append('%-26s %-24s : @pending %s' % (name, sig, sym)); fail += 1
open(bg, 'w', encoding='utf-8').write('\n'.join(out))
# ---- ganchos por fotograma del modulo (HOOK handler_hooks[]): se copian como @helper y se registran con @hook ----
hooklines = []
EXTRA_FUNCS = {'libmod_input': ['key_init', 'mouse_init', 'touch_init', 'joy_init', 'sensors_init', 'key_exit', 'joy_exit', 'sensors_exit', 'touch_exit', 'mouse_exit']}
def copy_func(fn):
    r = find_def(fn)
    if not r: return False
    text, tt, at = r
    hn = 'bgdn_hk_' + short + '_' + fn
    body = with_macros(text, tt, at)
    for rx, rp in REWRITES: body = re.sub(rx, rp, body)
    res = resolve(fn, rename(rewrite_vars(body), fn, hn))
    if not res: print('  funcion %s: no se puede copiar' % fn); return False
    wrap, deps, order = res
    for k in order:
        if k not in depall: depall[k] = deps[k]
    depall[hn] = wrap
    return True
for _fn in EXTRA_FUNCS.get(mod, []): copy_func(_fn)
if mod in ('libmod_input',):
    for f, t in srcs.items():
        m = re.search(r'handler_hooks\s*\)\s*\[\]\s*=\s*\{(.*?)\}\s*;', t, flags=re.S)
        if not m: continue
        for pr, fn in re.findall(r'\{\s*(\d+)\s*,\s*(\w+)\s*\}', m.group(1)):
            r = find_def(fn)
            if not r: print('  gancho %s: sin definicion' % fn); continue
            text, tt, at = r
            body = rewrite_vars(with_macros(text, tt, at))
            hn = 'bgdn_hk_' + short + '_' + fn
            body = rename(body, fn, hn)
            res = resolve(fn, body)
            if not res: print('  gancho %s: no se puede copiar' % fn); continue
            wrap, deps, order = res
            for k in order:
                if k not in depall: depall[k] = deps[k]
            depall[hn] = wrap
            hooklines.append('@hook %s %s()' % (pr, hn))
w = ['# %s.wrap.bgdn - envoltorios de %s copiados tal cual (generado por scripts/bgd3/native/gen_wrappers.py; no editar)' % (mod, mod),
     '@include <bgdcore/native_compat.h>'] + ['@include ' + i for i in includes] + ['']
_pd = add_protos(depall)
for k in toposort(depall): w += ['@helper ' + k, _pd[k], '@end', '']
for sym, h in helpers:
    if 'bgdn_w_' + sym not in depall: w += ['@helper bgdn_w_' + sym, h, '@end', '']
w += hooklines
open(d + '/' + mod + '.wrap.bgdn', 'w', encoding='utf-8').write('\n'.join(w))
print('%s: %d con @wrap, %d siguen @pending' % (mod, done, fail))
