#!/bin/bash
# Capturas: ejecuta cada .prg ya compilado por smoke_examples.sh (directorios <nombre> y <nombre>.new) con ambos bgdi en una
# pantalla virtual y compara la imagen a los N segundos. Los programas con animacion o azar pueden diferir sin ser un fallo:
# mirar las imagenes. No borra nada.
# Uso: xvfb-run -a -s "-screen 0 1280x720x24" scripts/bgd3/shots_examples.sh <directorio smoke.XXXXXX> [segundos=3]
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
REF="$ROOT/build/ref/src/build/linux-gnu/bin"; NEW="$ROOT/build/linux-gnu/bin"
W=${1:?falta el directorio de smoke_examples.sh}; T=${2:-3}
export LIBGL_ALWAYS_SOFTWARE=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 vblank_mode=0; unset WAYLAND_DISPLAY
OUT=$(mktemp -d "$W/shots.XXXXXX"); echo "capturas: $OUT"
shot() {   # bin dir salida
    local dcb pid
    dcb=$(cd "$2" && ls *.dcb 2>/dev/null | head -1); [ -n "$dcb" ] || return 1
    (cd "$2" && LD_LIBRARY_PATH="$1" exec "$([ -x "$1/bgd3i" ] && echo "$1/bgd3i" || echo "$1/bgdi")" "$dcb" >/dev/null 2>&1) & pid=$!
    sleep "$T"
    import -window root "$3" 2>/dev/null
    kill -KILL $pid 2>/dev/null; wait $pid 2>/dev/null
    return 0
}
for d in "$W"/*.new; do
    o=${d%.new}; n=$(basename "$o")
    shot "$REF" "$o" "$OUT/$n.ref.png" || continue
    shot "$NEW" "$d" "$OUT/$n.new.png"
    diff=$(compare -metric AE "$OUT/$n.ref.png" "$OUT/$n.new.png" null: 2>&1 | awk '{print $1}')
    negro=$(identify -format '%k' "$OUT/$n.ref.png" 2>/dev/null)
    echo "$diff colores_ref=$negro $n"
done
