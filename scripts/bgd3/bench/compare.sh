#!/bin/bash
# La prueba que importa: BGD2 (.dcb) frente a C nativo sobre libbgd3core (y de paso bgdi de bgd3). Mediana de 5.
# Necesita ./build.sh linux y la referencia (scripts/bgd3/make_reference.sh). Abre ventanas si hay GPU real. No borra nada.
# Uso: scripts/bgd3/bench/compare.sh <directorio-de-trabajo>
ROOT="$(cd "$(dirname "$0")/../../.." && pwd)"; B="$ROOT/scripts/bgd3/bench"
R="$ROOT/build/ref/src/build/linux-gnu/bin"; N="$ROOT/build/linux-gnu/bin"; GL="$ROOT/vendor/sdl-gpu/build/linux-gnu/SDL_gpu/lib"
mkdir -p "${1:?falta el directorio de trabajo}"; D=$(mktemp -d "$(cd "$1" && pwd)/bench.XXXXXX") || exit 2; echo "trabajo: $D"
CFG=$(dirname "$(dirname "$(find "$ROOT/build/linux-gnu" -path '*bgdcore/config.h' | head -1)")")
for p in core core_sin_grafico; do
    src="$B/bench_sprites_$p.c"; [ $p = core ] && src="$ROOT/bgdcore/bench/bench_sprites_core.c"
    gcc -O3 -DNDEBUG -I"$ROOT/bgdcore/include" -I"$CFG" $(sdl2-config --cflags) -I"$ROOT/vendor/sdl-gpu/include" "$src" -o "$D/$p" \
        -L"$N" -lbgd3core $(sdl2-config --libs) || exit 1
done
cp "$B/bench_sprites.prg" "$B/bench_sprites_sin_grafico.prg" "$D/"; cd "$D"
export vblank_mode=0 __GL_SYNC_TO_VBLANK=0 SDL_AUDIODRIVER=dummy
for p in bench_sprites bench_sprites_sin_grafico; do LD_LIBRARY_PATH=$R "$R/bgdc" $p.prg >/dev/null 2>&1; done
ms()  { grep -ao 'ms=[0-9]*' | cut -d= -f2; }
med() { echo $1 | tr ' ' '\n' | sort -n | sed -n 3p; }
for caso in "bench_sprites core con-grafico" "bench_sprites_sin_grafico core_sin_grafico sin-grafico"; do
    set -- $caso
    for n in 1000 3000 10000 30000; do
        a=""; b=""; c=""
        for k in 1 2 3 4 5; do
            a="$a $(LD_LIBRARY_PATH=$R timeout -s KILL 120 "$R/bgdi" $1.dcb $n 300 2>/dev/null | ms)"
            b="$b $(LD_LIBRARY_PATH=$N timeout -s KILL 120 "$N/bgd3i" $1.dcb $n 300 2>/dev/null | ms)"
            c="$c $(LD_LIBRARY_PATH=$N:$GL timeout -s KILL 120 ./$2 $n 300 2>/dev/null | ms)"
        done
        echo "$3 n=$n  BGD2=$(med "$a")  BGD3(.dcb)=$(med "$b")  C=$(med "$c")  (ms por 300 frames)"
    done
done
