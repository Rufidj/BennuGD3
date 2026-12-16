#!/bin/bash
# Humo sobre los ejemplos y juegos de BGD2: compila cada .prg con la referencia y ejecuta el mismo .dcb 6 s con ambos bgdi.
# Imprime "<salida ref> <salida bgd3> <prg>"; comparar tambien los run.log. No borra nada (directorio nuevo cada vez).
# Uso: xvfb-run -a scripts/bgd3/smoke_examples.sh <directorio-de-trabajo>
# cada .prg: copia su directorio, compila con el bgdc de referencia, ejecuta el mismo dcb 6 s con ambos bgdi
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"; MAIN="${BGD2_MAIN:-$HOME/bennugd2}"; REF=$ROOT/build/ref/src/build/linux-gnu/bin; NEW=$ROOT/build/linux-gnu/bin
mkdir -p "${1:?falta el directorio de trabajo}"; W=$(mktemp -d "$(cd "$1" && pwd)/smoke.XXXXXX") || exit 2; echo "trabajo: $W"; export LIBGL_ALWAYS_SOFTWARE=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11; unset WAYLAND_DISPLAY
for prg in "$MAIN"/examples/*/*.prg "$MAIN"/games/{bgd2-columns,BGD2-BubbleBobble,bennushooter,bgd-pacman,bgd-galaxian,SudoQ,puzsion,Invaders,Goody,balloon-fight}/*.prg; do
    [ -f "$prg" ] || continue
    dir=$(dirname "$prg"); n=$(echo "${prg#"$MAIN"/}" | tr '/ ' '__')
    d=$W/$n; mkdir -p $d; cp -r "$dir/." $d/ 2>/dev/null
    base=$(basename "$prg")
    (cd $d && LD_LIBRARY_PATH=$REF timeout 60 $REF/bgdc "$base" > bgdc.log 2>&1)
    dcb="${base%.prg}.dcb"; [ -f "$d/$dcb" ] || continue
    cp -r $d $d.new
    (cd $d     && LD_LIBRARY_PATH=$REF timeout -s KILL 6 $REF/bgdi "$dcb" > run.log 2>&1); a=$?
    (cd $d.new && LD_LIBRARY_PATH=$NEW timeout -s KILL 6 $NEW/bgd3i "$dcb" > run.log 2>&1); b=$?
    echo "$a $b ${prg#"$MAIN"/}"
done
