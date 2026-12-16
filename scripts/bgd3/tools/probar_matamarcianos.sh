#!/bin/bash
# Maneja el ejemplo matamarcianos con teclado y raton reales (xdotool) y guarda capturas. Comprueba a ojo: titulo de la
# ventana, que la nave se mueva con las flechas y siga al raton (posicion 500 de 640 -> ~250 de 320) y que dispare.
# Necesita ./build.sh linux. No borra nada.
# Uso: xvfb-run -a -s "-screen 0 640x400x24" scripts/bgd3/tools/probar_matamarcianos.sh <directorio-de-trabajo>
ROOT="$(cd "$(dirname "$0")/../../.." && pwd)"; N="$ROOT/build/linux-gnu/bin"
mkdir -p "${1:?falta el directorio de trabajo}"; D=$(mktemp -d "$(cd "$1" && pwd)/mata.XXXXXX") || exit 2; echo "trabajo: $D"
CFG=$(dirname "$(dirname "$(find "$ROOT/build/linux-gnu" -path '*bgdcore/config.h' | head -1)")")
gcc -std=gnu99 -O2 -g -Wall -I"$ROOT/bgdcore/include" -I"$CFG" $(sdl2-config --cflags) -I"$ROOT/vendor/sdl-gpu/include" \
    "$ROOT/bgdcore/examples/matamarcianos.c" -o "$D/mata" -L"$N" -lbgd3core $(sdl2-config --libs) || exit 1
export LIBGL_ALWAYS_SOFTWARE=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11; unset WAYLAND_DISPLAY
cd "$D"; LD_LIBRARY_PATH=$N stdbuf -oL timeout -s KILL 60 ./mata --assets "$ROOT/examples" > salida.txt 2>&1 & p=$!
sleep 3
w=$(xdotool search --onlyvisible --name . | tail -1); echo "ventana: [$(xdotool getwindowname "$w")]"; xdotool windowfocus "$w" 2>/dev/null
shot() { sleep 0.4; import -window root -crop 640x400+0+0 "$1.png"; }
shot inicio
xdotool keydown Left; sleep 1.2; xdotool keyup Left; shot izquierda
xdotool keydown space; sleep 0.6; shot disparo; xdotool keyup space
xdotool mousemove --window "$w" 500 100; shot raton_500
xdotool mousemove --window "$w" 100 100; shot raton_100
xdotool keydown Escape; sleep 0.3; xdotool keyup Escape
wait $p; echo "salida=$?"; grep -a '^matamarcianos' salida.txt
