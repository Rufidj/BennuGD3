#!/bin/bash
# BGD3 bootstrap: deja en este arbol lo que no se versiona. Todo son COPIAS: BGD3 no enlaza a ningun otro arbol.
#   sh scripts/bgd3/bootstrap.sh [carpeta_con_las_dependencias_de_android]   (por defecto no copia nada de Android)
# Los submodulos se traen con git; el SDL2 de Linux lo compila build.sh (vendor/build-sdl2.sh). No borra ni sobrescribe.
set -e
DST="$(cd "$(dirname "$0")/../.." && pwd)"
# solo los submodulos vacios: git no puede inicializar uno en una carpeta que ya tiene ficheros
git -C "$DST" config -f .gitmodules --get-regexp '\.path$' | while read -r _ sm; do
    if [ -z "$(ls -A "$DST/$sm" 2>/dev/null)" ]; then git -C "$DST" submodule update --init "$sm"
    else echo "ok (ya existe): $sm"; fi
done
if [ -n "$1" ]; then
    if [ -e "$DST/vendor/android" ]; then echo "ok (ya existe): vendor/android"
    else
        cp -a "$1" "$DST/vendor/android"
        # los .pc, .la y Makefile llevan la ruta donde se compilaron
        SRC="$(cd "$1" && pwd)"
        grep -rlIZ "$SRC" "$DST/vendor/android" | xargs -0 -r sed -i "s|$SRC|$DST/vendor/android|g"
        echo "copiado: vendor/android"
    fi
fi
echo "bootstrap listo: $DST"
