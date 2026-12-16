#!/bin/bash
# Construye el BGD2 de REFERENCIA para el arnes de regresion: exporta el commit de master (git archive: solo lee, no toca
# el repositorio principal) en build/ref/ y lo compila alli. Uso: scripts/bgd3/make_reference.sh [commit=b6f9689]
set -e
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
MAIN="${BGD2_MAIN:-$HOME/bennugd2}"
REV="${1:-b6f9689}"   # BGD2 del que sale BGD3
REF="$ROOT/build/ref"
SHA=$(git -C "$ROOT" rev-parse "$REV")
if [ -x "$REF/src/build/linux-gnu/bin/bgdi" ] && [ "$(cat "$REF/sha" 2>/dev/null)" = "$SHA" ]; then
    echo "referencia ya construida: $SHA"; exit 0
fi
# No borra nada: si ya hay una referencia de otro commit (o a medias), se avisa y decide la persona.
if [ -e "$REF" ]; then
    echo "ya existe $REF (y no es la referencia $SHA): muevelo a otro sitio y repite"; exit 1
fi
mkdir -p "$REF/src"
git -C "$ROOT" archive "$SHA" | tar -x -C "$REF/src"
for d in sdl-gpu theoraplay; do
    mkdir -p "$REF/src/vendor/$d"
    tar -C "$MAIN/vendor/$d" --exclude=./.git -cf - . | tar -C "$REF/src/vendor/$d" -xf -
done
# Solo en la COPIA de referencia (nunca en master): se quitan los mensajes de error de red de BGD2 (perror/fprintf en libmod_net/net.c).
# El comportamiento es el mismo que en bgd3; solo cambia el texto que BGD2 imprime, y asi el humo no marca una diferencia que no lo es.
sed -i -e '/^[[:space:]]*perror(.*);[[:space:]]*$/d' -e '/fprintf(stderr, "Error: could not connect\/bind\\n");/d' "$REF/src/modules/libmod_net/net.c"
(cd "$REF/src" && ./build.sh linux > "$REF/build.log" 2>&1) || { grep -E 'error|rror:' "$REF/build.log" | head; exit 1; }
echo "$SHA" > "$REF/sha"
echo "referencia construida: $SHA en $REF/src/build/linux-gnu/bin"
