#!/usr/bin/env python3
"""Pasa los accesos a memoria del programa de las plantillas .bgdn a tipos sin alinear (bgdn_i64, de bgdcore/native.h).

Las variables de un struct o las privadas de un proceso pueden quedar en cualquier desplazamiento (BGD no alinea: un BYTE seguido de un STRING
deja el hueco de 64 bits en un desplazamiento impar), asi que desreferenciar `int64_t *` sobre un puntero del programa es comportamiento
indefinido (UBSan -fsanitize=alignment) y falla en arquitecturas estrictas. Idempotente. Uso: unalign_bgdn.py fichero.bgdn [...] [--check]
(--check solo cuenta). Se ejecuta con encoding latin-1 como el resto de utilidades de .bgdn."""
import re, sys

RULES = [
    # punteros del programa que llegan como parametro ( p0, p1... ) o como direccion de global ( bgdn_glo + ... )
    (re.compile(r'\(\s*(const\s+)?int64_t\s*\*\s*\)\s*\(\s*(intptr_t|bgdn_glo)'), lambda m: '( ' + (m.group(1) or '') + 'bgdn_i64 * )( ' + m.group(2)),
    # parametros de helpers que reciben variables o arrays del programa
    (re.compile(r'\b(const\s+)?int64_t\s*\*\s*(slot|arr|args|out|reg)\b'), lambda m: (m.group(1) or '') + 'bgdn_i64 * ' + m.group(2)),
]

def convert(text):
    n = 0
    for rx, fn in RULES:
        text, k = rx.subn(fn, text); n += k
    return text, n

if __name__ == '__main__':
    check = '--check' in sys.argv
    for p in [a for a in sys.argv[1:] if not a.startswith('--')]:
        s = open(p, encoding='latin-1').read()
        t, n = convert(s)
        print('%s: %d cambios' % (p, n))
        if n and not check:
            open(p, 'w', encoding='latin-1').write(t)
