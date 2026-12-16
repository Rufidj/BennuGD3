#!/bin/sh
# Comprueba que la etapa actual compila y deja un producto usable. Uso: scripts/bgd3/check_product.sh <directorio-de-trabajo>
#  - libbgdcore en varias configuraciones (por defecto, multidraw, SDL_Renderer, sin SDL), con sus ejemplos
#  - con BGD2=1: ademas build.sh linux del arbol BGD2 y un programa .prg compilado con bgdc y ejecutado con bgdi
#  - instalacion en un prefijo y compilacion de programas EXTERNOS contra lo instalado (pkg-config), y ejecucion
set -e
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
W=${1:?falta el directorio de trabajo}
mkdir -p "$W"
W=$(cd "$W" && pwd)
J=$(nproc 2>/dev/null || echo 4)

for cfg in "default:" "multidraw:-DBGDCORE_MULTIDRAW=ON" "renderer:-DBGDCORE_GFX_BACKEND=SDL_RENDERER -DBGDCORE_MULTIDRAW=ON" \
           "shared:-DBGDCORE_SHARED=ON" "nosdl:-DBGDCORE_WITH_SDL2=OFF"; do
    name=${cfg%%:*}
    opts=${cfg#*:}
    echo "== $name"
    cmake -S "$ROOT/bgdcore" -B "$W/$name" -DBGDCORE_BUILD_TESTS=OFF -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$W/$name/prefix" $opts > "$W/$name.cfg.log" 2>&1
    cmake --build "$W/$name" -j "$J" > "$W/$name.build.log" 2>&1 || { grep -E 'error|rror:' "$W/$name.build.log" | head; exit 1; }
    cmake --install "$W/$name" > "$W/$name.install.log" 2>&1

    pc=$(dirname "$(find "$W/$name/prefix" -name bgdcore.pc)")
    flags=$(PKG_CONFIG_PATH="$pc" pkg-config --cflags --libs bgdcore)
    libdir=$(PKG_CONFIG_PATH="$pc" pkg-config --variable=libdir bgdcore)
    # shellcheck disable=SC2086
    cc -std=c99 -Wall "$ROOT/bgdcore/examples/01_virtual_processes.c" -o "$W/$name/ext_processes" $flags
    cc -std=c99 -Wall "$ROOT/bgdcore/examples/02_frame_on_exit.c" -o "$W/$name/ext_frame" $flags
    LD_LIBRARY_PATH="$libdir" "$W/$name/ext_processes" > "$W/$name.processes.log"
    LD_LIBRARY_PATH="$libdir" timeout 30 "$W/$name/ext_frame" > "$W/$name.frame.log"; grep -q adios "$W/$name.frame.log"
    echo "   libreria instalada + programa externo sin graficos: OK"
    if [ "$name" != nosdl ]; then
        # shellcheck disable=SC2086
        cc -std=c99 -Wall "$ROOT/bgdcore/examples/sprites.c" -o "$W/$name/ext_sprites" $flags
        # shellcheck disable=SC2086
        cc -std=gnu99 -Wall "$ROOT/bgdcore/examples/matamarcianos.c" -o "$W/$name/ext_matamarcianos" $flags
        if [ "$name" = renderer ]; then
            BGC_SOFTWARE=1 SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy LD_LIBRARY_PATH="$libdir" "$W/$name/ext_sprites" 200 20 | tail -1
        elif [ -n "$DISPLAY$WAYLAND_DISPLAY" ]; then
            LD_LIBRARY_PATH="$libdir" "$W/$name/ext_sprites" 200 20 | tail -1
        else
            echo "   (sin display: sprites compilado y enlazado, no ejecutado)"
        fi
    fi
done
if [ "${BGD2:-0}" = 1 ]; then
    echo "== BGD2 (bgdc / bgdi)"
    (cd "$ROOT" && ./build.sh linux > "$W/bgd2.build.log" 2>&1) || { grep -E 'error|rror:' "$W/bgd2.build.log" | head; exit 1; }
    bin="$ROOT/build/linux-gnu/bin"
    printf 'import "libmod_misc";\nprocess main()\nbegin\n    say("bgd2 ok " + 6 * 7);\nend\n' > "$W/hello.prg"
    (cd "$W" && LD_LIBRARY_PATH="$bin" "$bin/bgdc" hello.prg > bgd2.bgdc.log 2>&1 && LD_LIBRARY_PATH="$bin" "$bin/bgdi" hello.dcb > bgd2.bgdi.log 2>&1)
    grep -q 'bgd2 ok 42' "$W/bgd2.bgdi.log" || { cat "$W/bgd2.bgdc.log" "$W/bgd2.bgdi.log"; exit 1; }
    echo "   bgdc compila y bgdi ejecuta: OK"
fi
echo "TODO OK"
