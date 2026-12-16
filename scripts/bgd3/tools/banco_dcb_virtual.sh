#!/bin/bash
# Modo .dcb: BGD2 frente a bgd3, 9 repeticiones alternas (mediana y rango). El directorio debe contener bench_sprites.dcb y
# bench_sprites_sin_grafico.dcb compilados con la referencia. No borra nada.
# Uso: xvfb-run -a -s "-screen 0 1280x720x24" scripts/bgd3/tools/banco_dcb_virtual.sh <directorio>
ROOT="$(cd "$(dirname "$0")/../../.." && pwd)"
export SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 vblank_mode=0 __GL_SYNC_TO_VBLANK=0; unset WAYLAND_DISPLAY
cd "$1"; R="$ROOT/build/ref/src/build/linux-gnu/bin"; N="$ROOT/build/linux-gnu/bin"
med() { echo $1 | tr ' ' '\n' | sort -n | sed -n 5p; }
for p in bench_sprites_sin_grafico bench_sprites; do for n in 10000 1000; do
  f=600; r=""; w=""
  for k in 1 2 3 4 5 6 7 8 9; do
    r="$r $(LD_LIBRARY_PATH=$R timeout -s KILL 90 $R/bgdi $p.dcb $n $f 2>/dev/null | grep -ao 'ms=[0-9]*' | cut -d= -f2)"
    w="$w $(LD_LIBRARY_PATH=$N timeout -s KILL 90 $N/bgd3i $p.dcb $n $f 2>/dev/null | grep -ao 'ms=[0-9]*' | cut -d= -f2)"
  done
  a=$(med "$r"); b=$(med "$w"); echo "$p n=$n frames=$f  BGD2=$a  BGD3=$b  dif=$(( (b-a)*100/a ))%   [rango BGD2 $(echo $r | tr ' ' '\n' | sort -n | sed -n '1p;$p' | tr '\n' ' ') / BGD3 $(echo $w | tr ' ' '\n' | sort -n | sed -n '1p;$p' | tr '\n' ' ')]"
done; done
