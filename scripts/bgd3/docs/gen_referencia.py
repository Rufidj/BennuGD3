#!/usr/bin/env python3
"""Genera el esqueleto de la referencia (un contrato por símbolo) en docs/referencia/.

   bgdscript/<modulo>.md   constantes, tipos, globales, locales y funciones que exporta cada libmod_*
   c/<cabecera>.md         funciones BGC_API de cada cabecera pública de libbgdcore

Se puede volver a ejecutar: el texto escrito entre `<!-- contrato:ID -->` y `<!-- /contrato -->` se conserva.
Los contratos de símbolos que ya no existen pasan al final del fichero, en «Sin símbolo».
Uso: python3 scripts/bgd3/docs/gen_referencia.py [--solo-resumen]
"""
import collections, glob, os, re, subprocess, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '../../..'))
OUT = ROOT + '/docs/referencia'
ONLY_SUMMARY = '--solo-resumen' in sys.argv

TIPOS = {'I': 'INT', 'B': 'BYTE', 'W': 'WORD', 'Q': 'INT64', 'F': 'FLOAT', 'D': 'DOUBLE', 'S': 'STRING', 'P': 'POINTER'}
PLANTILLA = '- **Qué hace:** \n- **Parámetros:** \n- **Devuelve:** \n- **Errores:** \n- **Notas:** '
BLOQUE = re.compile(r'<!-- contrato:(.*?) -->\n(.*?)\n<!-- /contrato -->', re.S)


def preprocesar(path):
    """Expande las macros de un *_exports.h (las tablas de globales y locales salen del core) sin las cabeceras del motor."""
    src = open(path, encoding='utf-8', errors='replace').read()
    src = re.sub(r'^[ \t]*#[ \t]*include.*$', '', src, flags=re.M)
    head = ('#include "bgdcore/gfx/state_layout.h"\n#include "bgdcore/gfx/render_layout.h"\n'
            '#define FUNC(n,p,r,f) @F@ n | p | r @\n#define __bgdexport(m,n) n\n')
    r = subprocess.run(['gcc', '-E', '-P', '-x', 'c', '-I' + ROOT + '/bgdcore/include', '-'],
                       input=head + src, capture_output=True, text=True)
    if r.returncode:
        sys.exit('gcc -E %s:\n%s' % (path, r.stderr))
    return r.stdout


def cadena(texto, nombre):
    """Contenido de `char * nombre = "..." "...";` con los saltos de línea reales."""
    m = re.search(r'\b%s\s*=\s*((?:"(?:\\.|[^"\\])*"\s*)+);' % nombre, texto)
    if not m:
        return ''
    s = ''.join(re.findall(r'"((?:\\.|[^"\\])*)"', m.group(1)))
    return s.replace('\\n', '\n').replace('\\"', '"').strip()


def tabla(texto, nombre):
    m = re.search(r'\b%s\s*\[\s*\]\s*=\s*\{(.*?)\n?\}\s*;' % nombre, texto, re.S)
    return m.group(1) if m else ''


def miembros(defs):
    """Nombres declarados en el nivel superior de un bloque de declaraciones BGDScript."""
    out, nivel = [], 0
    for trozo in re.split(r'[\n;]', defs):
        t = trozo.strip()
        if not t:
            continue
        if re.match(r'(STRUCT|TYPE)\b', t, re.I):
            if nivel == 0:
                out.append(' '.join(t.split()[:2]))
            nivel += 1
        elif re.match(r'END\b', t, re.I):
            nivel -= 1
        elif nivel == 0:
            out.append(' '.join(t.split('=')[0].split()))
    return out


def bgdscript():
    mods = {}
    for h in sorted(glob.glob(ROOT + '/bgdmodules/libmod_*/libmod_*_exports.h')):
        mod = os.path.basename(h)[:-len('_exports.h')]
        if mod == 'libmod_example':
            continue
        t = preprocesar(h)
        entradas = []
        for n in dict.fromkeys(re.findall(r'\{\s*"(\w+)"\s*,\s*TYPE_\w+', tabla(t, 'constants_def'))):
            entradas.append(('Constantes', n, n, ''))
        for sec, var in (('Tipos', 'types_def'), ('Globales', 'globals_def'), ('Locales', 'locals_def')):
            for d in miembros(cadena(t, var)):
                entradas.append((sec, d, d, ''))
        for n, p, r in re.findall(r'@F@\s*"(\w+)"\s*\|\s*"(\w*)"\s*\|\s*(\w+)\s*@', t):
            firma = '%s(%s) : %s' % (n, ', '.join(TIPOS.get(c, c) for c in p), r.replace('TYPE_', ''))
            entradas.append(('Funciones', '%s/%s' % (n, p), firma, ''))
        mods[mod] = entradas
    return mods


def api_c():
    mods = {}
    base = ROOT + '/bgdcore/include/bgdcore'
    for h in sorted(glob.glob(base + '/**/*.h', recursive=True)):
        src = open(h, encoding='utf-8', errors='replace').read()
        entradas = []
        for m in re.finditer(r'^[ \t]*BGC_API\s+([^;{]*?\([^;{]*\))\s*;[ \t]*(/\*.*?\*/|//[^\n]*)?', src, re.M | re.S):
            proto = ' '.join(re.sub(r'/\*.*?\*/', ' ', m.group(1), flags=re.S).split())
            nombre = re.search(r'(\w+)\s*\(', proto)
            if not nombre:
                continue
            antes = re.search(r'/\*(?:(?!\*/).)*\*/[ \t]*\n\Z', src[:m.start()], re.S)
            nota = ' '.join(x for x in (antes and antes.group(0), m.group(2)) if x)
            nota = ' '.join(re.sub(r'/\*+|\*+/|^\s*\*|^\s*//', ' ', nota, flags=re.M).split())
            entradas.append(('Funciones', nombre.group(1), proto, nota))
        if entradas:
            mods[os.path.relpath(h, base)[:-2].replace('/', '_')] = entradas
    return mods


def escribir(carpeta, mod, entradas):
    path = '%s/%s/%s.md' % (OUT, carpeta, mod)
    previos = dict(BLOQUE.findall(open(path, encoding='utf-8').read())) if os.path.exists(path) else {}
    lineas, vistos, seccion = ['# %s' % mod, ''], set(), None
    for sec, ident, firma, nota in entradas:
        clave = '%s:%s' % (sec, ident)
        if clave in vistos:
            continue
        vistos.add(clave)
        if sec != seccion:
            lineas += ['## ' + sec, '']
            seccion = sec
        lineas += ['### `%s`' % firma, '']
        if nota:
            lineas += ['> Cabecera: ' + nota, '']
        lineas += ['<!-- contrato:%s -->' % clave, previos.get(clave, PLANTILLA), '<!-- /contrato -->', '']
    huerfanos = [(k, v) for k, v in previos.items() if k not in vistos and v != PLANTILLA]
    if huerfanos:
        lineas += ['## Sin símbolo', '']
        for k, v in huerfanos:
            lineas += ['### `%s`' % k, '', '<!-- contrato:%s -->' % k, v, '<!-- /contrato -->', '']
    os.makedirs(os.path.dirname(path), exist_ok=True)
    open(path, 'w', encoding='utf-8').write('\n'.join(lineas))
    return len(vistos)


indice = ['# Referencia de BGD3', '', 'Generada por `scripts/bgd3/docs/gen_referencia.py`; solo se rellena a mano lo que va entre las marcas de contrato.', '']
for carpeta, titulo, datos in (('bgdscript', 'BGDScript', bgdscript()), ('c', 'C (libbgdcore)', api_c())):
    indice += ['## ' + titulo, '', '| Fichero | Símbolos |', '|---|---|']
    total = collections.Counter()
    for mod, entradas in datos.items():
        n = len({(s, i) for s, i, _, _ in entradas}) if ONLY_SUMMARY else escribir(carpeta, mod, entradas)
        for s, _ in {(s, i) for s, i, _, _ in entradas}:
            total[s] += 1
        indice.append('| [%s](%s/%s.md) | %d |' % (mod, carpeta, mod, n))
    indice.append('')
    print(titulo, dict(total))
if not ONLY_SUMMARY:
    open(OUT + '/README.md', 'w', encoding='utf-8').write('\n'.join(indice))
