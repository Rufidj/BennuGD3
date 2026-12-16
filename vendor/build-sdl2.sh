#!/bin/sh
# SDL2 real para Linux (muchas distribuciones solo traen sdl2-compat, que es SDL3 por debajo y se comporta distinto, p. ej. al
# leer la pantalla con OpenGL). Uso: build-sdl2.sh [triplete]. Deja la instalacion en vendor/sdl2/<triplete>/.
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
V=2.28.4
SO=libSDL2-2.0.so.0.2800.4
T=${1:-linux-gnu}
D=$HERE/sdl2
if [ ! -f "$D/$T/lib/$SO" ]; then
    mkdir -p "$D/src"
    [ -f "$D/SDL-release-$V.tar.gz" ] || curl -fL -o "$D/SDL-release-$V.tar.gz" "https://github.com/libsdl-org/SDL/archive/refs/tags/release-$V.tar.gz"
    [ -d "$D/src/SDL-release-$V" ] || tar -xzf "$D/SDL-release-$V.tar.gz" -C "$D/src"
    # -Wno-incompatible-pointer-types: el backend de PipeWire de 2.28 no compila sin el con PipeWire y GCC actuales
    cmake -S "$D/src/SDL-release-$V" -B "$D/build/$T-$V" -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$D/$T" \
          -DCMAKE_INSTALL_LIBDIR=lib -DSDL_STATIC=OFF -DSDL_TEST=OFF -DCMAKE_C_FLAGS=-Wno-incompatible-pointer-types
    cmake --build "$D/build/$T-$V" -j"$(nproc)"
    cmake --install "$D/build/$T-$V"
fi
# SDL_mixer y SDL_image son los del sistema: sus cabeceras se COPIAN junto a las de nuestro SDL2. Con un enlace, GCC lo
# resuelve hasta /usr/include/SDL2 y desde alli coge tambien los SDL_*.h del sistema.
for h in SDL_mixer.h SDL_image.h; do
    [ -f "/usr/include/SDL2/$h" ] && cp --remove-destination "/usr/include/SDL2/$h" "$D/$T/include/SDL2/$h"
done
exit 0
