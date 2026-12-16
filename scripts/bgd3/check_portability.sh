#!/bin/sh
# Compila (sin enlazar) todas las fuentes de libbgdcore con cada toolchain disponible y los dos backends de gfx.
# Uso: scripts/bgd3/check_portability.sh <directorio-de-trabajo>
# Base/objetos/plataforma: -std=c99 -pedantic -Werror. gfx: -std=gnu99 y los avisos como en la build normal, pero
# declaraciones implicitas, tipos de puntero incompatibles y conversiones int<->puntero son error.
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
W=${1:?falta el directorio de trabajo}
mkdir -p "$W"
B="$ROOT/bgdcore"
THEORA="-isystem $ROOT/vendor/theoraplay"
SDLINC="-isystem $ROOT/vendor/android/SDL2-2.32.6/include -isystem $ROOT/vendor/android/SDL2_mixer-2.8.1/include -isystem $ROOT/vendor/android/SDL2_image-2.8.8/include"
GPUINC="-isystem $ROOT/vendor/sdl-gpu/include"
NDK=${ANDROID_NDK:-$HOME/Android/Sdk/ndk/27.0.12077973}
NDKBIN=$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin
fail=0

mkconfig() {   # $1 = SDL_GPU | SDL_RENDERER
    mkdir -p "$W/cfg_$1/bgdcore"
    sed -e "s/#cmakedefine BGC_GFX_$1.*/#define BGC_GFX_$1 1/" \
        -e 's/#cmakedefine \(BGC_WITH_SDL2\|BGC_WITH_AUDIO\|BGC_WITH_IMAGE\|BGC_WITH_GFX\).*/#define \1 1/' \
        -e 's/#cmakedefine \(ENABLE_MULTIDRAW\).*/#define \1 1/' \
        -e 's/#cmakedefine .*//' "$B/include/bgdcore/config.h.in" > "$W/cfg_$1/bgdcore/config.h"
}
mkconfig SDL_GPU
mkconfig SDL_RENDERER

check() {      # $1 nombre, $2 compilador (con flags), $3... flags extra de includes
    name=$1; cc=$2; shift 2
    command -v ${cc%% *} >/dev/null 2>&1 || { echo "-- $name: no disponible"; return; }
    for backend in SDL_GPU SDL_RENDERER; do
        # SDL_Renderer en Windows incluye GL/glew.h; si MinGW no lo tiene, vale el del submodulo sdl-gpu
        GLEW=
        case "$name-$backend" in mingw*-SDL_RENDERER)
            echo | $cc -E -include GL/glew.h -xc - >/dev/null 2>&1 || GLEW="-isystem $ROOT/vendor/sdl-gpu/src/externals/glew" ;; esac
        log="$W/$name-$backend.log"; : > "$log"; n=0; bad=0
        # clang: las funciones str* de glibc reciente usan _Generic en su macro; no es codigo nuestro
        PEDX=; case $name in clang) PEDX=-Wno-c11-extensions ;; esac
        for f in "$B"/src/*.c "$B"/src/*/*.c; do
            # video: solo donde hay cabeceras de theora (el build real lo desactiva si no estan)
            case $f in */src/gfx/media*) continue ;; esac
            case $f in
                */src/gfx/*) std="-std=gnu99 -Wall -Wno-unused -Wno-sign-compare -Werror=implicit-function-declaration -Werror=incompatible-pointer-types -Werror=int-conversion" ;;
                */regex.c)   std="-std=c99 -w" ;;
                *)           std="-std=c99 -pedantic -Wall -Werror $PEDX" ;;
            esac
            n=$((n + 1))
            # shellcheck disable=SC2086
            $cc $std -DBGC_BUILDING -DBGC_STATIC -I"$W/cfg_$backend" -I"$B/include" -I"$B/src" $GLEW "$@" -c "$f" -o "$W/obj.o" >> "$log" 2>&1 || { bad=$((bad + 1)); echo "FALLA $f" >> "$log"; }
        done
        if [ $bad = 0 ]; then echo "ok $name $backend: $n fuentes"; else echo "FALLA $name $backend: $bad de $n ($log)"; fail=1; fi
    done
}

# shellcheck disable=SC2086
{
check gcc       "gcc"      $(sdl2-config --cflags) $GPUINC
check gcc-m32   "gcc -m32" $(sdl2-config --cflags) $GPUINC
check clang     "clang"    $(sdl2-config --cflags) $GPUINC
check mingw64   "x86_64-w64-mingw32-gcc" $SDLINC $GPUINC
check mingw32   "i686-w64-mingw32-gcc"   $SDLINC $GPUINC
check android-arm64  "$NDKBIN/aarch64-linux-android24-clang"    $SDLINC $GPUINC -DANDROID -DUSE_OPENDIR
check android-arm    "$NDKBIN/armv7a-linux-androideabi24-clang" $SDLINC $GPUINC -DANDROID -DUSE_OPENDIR
check android-x86    "$NDKBIN/i686-linux-android24-clang"       $SDLINC $GPUINC -DANDROID -DUSE_OPENDIR
check android-x86_64 "$NDKBIN/x86_64-linux-android24-clang"     $SDLINC $GPUINC -DANDROID -DUSE_OPENDIR
}
[ $fail = 0 ] && echo "TODO OK" || exit 1
