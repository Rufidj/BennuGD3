#!/bin/bash
# Prueba las primitivas multiples de dibujo (draw_points/lines/rectangles), que solo existen con BGDCORE_MULTIDRAW=ON.
# Compila un build aparte (build/linux-multidraw, no toca build/linux-gnu) y pasa scripts/bgd3/native/tests_multidraw/*.prg por compare.sh.
# Uso: multidraw.sh <dir de trabajo> [--sin-compilar]
R=$(cd "$(dirname "$0")/../../.." && pwd); W=${1:?uso: multidraw.sh <dir de trabajo> [--sin-compilar]}; T=linux-multidraw; D=$R/build/$T
G=$R/vendor/sdl-gpu
if [ "$2" != "--sin-compilar" ]; then
  cmake -S "$R" -B "$D" -DTARGET=$T -DCMAKE_BUILD_TYPE=Release -DEXTRA_CFLAGS=" -DUSE_SDL2_GPU=1" -DUSE_SDL2_GPU=1 -DLIBRARY_BUILD_TYPE=SHARED \
    -DSTDLIBSFLAGS= -DINCLUDE_DIRECTORIES= -DBGDCORE_MULTIDRAW=ON -DBGDCORE_GFX_BACKEND=SDL_GPU \
    -DSDL_GPU_INCLUDE_DIR=$G/include -DSDL_GPU_LIBRARY=$G/build/linux-gnu/SDL_gpu/lib/libSDL2_gpu.so \
    -DBGC_SDL_GPU_INCLUDE_DIR=$G/include -DBGC_SDL_GPU_LIBRARY=$G/build/linux-gnu/SDL_gpu/lib/libSDL2_gpu.so > "$D.cfg.log" 2>&1 \
    && cmake --build "$D" -j"$(nproc)" > "$D.build.log" 2>&1 || { echo "no compila el build multidraw (ver $D.cfg.log / $D.build.log)"; exit 1; }
fi
BGD_BUILD=$D "$R/scripts/bgd3/native/compare.sh" "$W" "$R"/scripts/bgd3/native/tests_multidraw/*.prg
