#!/bin/bash
# Compila el benchmark en C contra libbgdcore y el SDL_gpu y SDL2 de este arbol (vendor/build-sdl-gpu.sh linux).
# Uso: bgdcore/bench/build.sh   (imprime la ruta del binario)
set -e
cd "$(dirname "$0")/.."
R="$PWD/.."
GPU="$R/vendor/sdl-gpu"
SDL2="$R/vendor/sdl2/linux-gnu"
OUT="${TMPDIR:-/tmp}/bgdcore-bench"; mkdir -p "$OUT"
# la biblioteca y config.h salen de la compilacion del motor
BIN="$R/build/linux-gnu/bin"; CFG="$R/build/linux-gnu/bgdcore/include"
[ -f "$BIN/libbgd3core.so" ] || { echo "Compila antes el motor: ./build.sh linux"; exit 1; }
gcc -std=gnu11 -O2 -Wall -Wextra -Wno-unused-parameter -Iinclude -I"$CFG" \
    $("$SDL2/bin/sdl2-config" --cflags) -I"$GPU/include" \
    bench/bench_sprites_c.c -o "$OUT/bench_sprites_c" \
    -L"$BIN" -Wl,-rpath,"$BIN" -lbgd3core \
    -L"$GPU/build/linux-gnu/SDL_gpu/lib" -Wl,-rpath,"$GPU/build/linux-gnu/SDL_gpu/lib" -lSDL2_gpu $("$SDL2/bin/sdl2-config" --libs) -lGL -lm
echo "$OUT/bench_sprites_c"
