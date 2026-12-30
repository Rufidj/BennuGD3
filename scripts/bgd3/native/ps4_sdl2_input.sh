#!/bin/bash
# SDL2 for PS4 with USB keyboard and mouse and the sensors of the controller (PacBrew's has none of them). Builds our fork,
# SplinterGU/SDL_PS4 (branch bgd3), and replaces libSDL2.a of the toolchain (the original is kept as .orig).
# A clone of PacBrew/SDL at bf797a5 works too: vendor/patches/ps4_sdl2_input.patch, with the same changes, is applied to it.
# Usage: OPENORBIS=<toolchain> ps4_sdl2_input.sh <clone of SplinterGU/SDL_PS4>
set -e
here=$(cd "$(dirname "$0")" && pwd); src=$(cd "$1" && pwd)
: "${OPENORBIS:=/opt/pacbrew/ps4/openorbis}"
export OPENORBIS
if [ "$(git -C "$src" rev-parse HEAD)" = bf797a5315c7dbc0757d8ae7228e2dff1bf370cb ]; then
    # the patch also lists two empty files that PacBrew/SDL does not have: left out
    SKIP="--exclude=src/sensor/ps4/*"
    git -C "$src" apply "$SKIP" --reverse --check "$here/../../../vendor/patches/ps4_sdl2_input.patch" 2>/dev/null || git -C "$src" apply "$SKIP" "$here/../../../vendor/patches/ps4_sdl2_input.patch"
fi
cmake -S "$src" -B "$src/build-ps4" -DCMAKE_TOOLCHAIN_FILE="$OPENORBIS/cmake/ps4.cmake" -DCMAKE_BUILD_TYPE=Release \
      -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TEST=OFF -DCMAKE_POLICY_VERSION_MINIMUM=3.5
cmake --build "$src/build-ps4" -j8 --target SDL2-static
L=$OPENORBIS/usr/lib
[ -e "$L/libSDL2.a.orig" ] || cp -p "$L/libSDL2.a" "$L/libSDL2.a.orig"
cp "$src/build-ps4/libSDL2.a" "$L/libSDL2.a"
[ -e "$L/pkgconfig/sdl2.pc.orig" ] || cp -p "$L/pkgconfig/sdl2.pc" "$L/pkgconfig/sdl2.pc.orig"
grep -q SceMouse "$L/pkgconfig/sdl2.pc" || sed -i 's/-lScePad /-lScePad -lSceKeyboard -lSceMouse /' "$L/pkgconfig/sdl2.pc"
echo "SDL2 con teclado y raton instalado en $L"
