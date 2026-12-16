#!/bin/sh
# Construye sdl-gpu (Vulkan) y libbgdcore para PS4 en build/x86_64-ps4-elf-vulkan. Con eso, el build-ps4.sh de un
# proyecto de `bgd3c -t c --project --platform ps4` sale con Vulkan sin tocar nada.
set -e
HERE=$(cd "$(dirname "$0")" && pwd); ROOT=$(cd "$HERE/../../../.." && pwd)
. "$HERE/env.sh"
[ -f "$PSB/build/mesa/src/amd/vulkan/libvulkan_radeon.a" ] || { echo "falta el kit en $BGD_PS4_KIT: $HERE/setup_kit.sh" >&2; exit 1; }
OUT=${BGD_PS4_OUT:-$ROOT/build/x86_64-ps4-elf-vulkan}
SDL=$OPENORBIS/usr
J=$(nproc)

cmake -S "$ROOT/vendor/sdl-gpu" -B "$OUT/sdlgpu" -DCMAKE_TOOLCHAIN_FILE="$PS4_KIT_DIR/toolchain/ps4-kit-toolchain.cmake" \
      -DCMAKE_BUILD_TYPE=Release -DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DENABLE_VULKAN=ON -DDISABLE_OPENGL=ON -DDISABLE_GLES=ON \
      -DBUILD_SHARED=OFF -DBUILD_STATIC=ON -DBUILD_DEMOS=OFF -DBUILD_TESTS=OFF -DBUILD_TOOLS=OFF -DBUILD_VIDEO_TEST=OFF \
      -DSDL2_INCLUDE_DIR="$SDL/include/SDL2" -DSDL2_LIBRARY="$SDL/lib/libSDL2.a" -DSDL2_DIR="$SDL/lib/cmake/SDL2" \
      -DVULKAN_HEADERS_DIR="$PSB/src/mesa/include" -Dglslang_DIR="$BGD_PS4_KIT/glslang/lib/cmake/glslang"
cmake --build "$OUT/sdlgpu" -j$J
GPU=$(find "$OUT/sdlgpu" -name libSDL2_gpu.a | head -1)
[ -n "$GPU" ] || { echo "no se genero libSDL2_gpu.a" >&2; exit 1; }

cmake -S "$ROOT/bgdcore" -B "$OUT" -DCMAKE_TOOLCHAIN_FILE="$OPENORBIS/cmake/ps4.cmake" -DCMAKE_BUILD_TYPE=Release -DPS4=1 -DPKG_CONFIG_EXECUTABLE="$(command -v pkg-config)" \
      -DBGDCORE_SHARED=OFF -DBGDCORE_BUILD_TESTS=OFF -DBGDCORE_BUILD_EXAMPLES=OFF -DBGDCORE_GFX_BACKEND=SDL_GPU \
      -DBGC_SDL_GPU_INCLUDE_DIR="$ROOT/vendor/sdl-gpu/include" -DBGC_SDL_GPU_LIBRARY="$GPU"
cmake --build "$OUT" --target bgdcore -j$J

G=$BGD_PS4_KIT/glslang/lib
cat > "$OUT/bgdn-ps4-vulkan.cmake" <<EOF
# generado por scripts/bgd3/native/ps4_vulkan/build.sh
set(PS4_KIT_DIR "$PS4_KIT_DIR")
set(PS4_KIT_NETFS OFF CACHE BOOL "" FORCE)
set(PS4_MESA_BUILD "$PSB/build/mesa" CACHE PATH "" FORCE)
set(PS4_MESA_SRC "$PSB/src/mesa" CACHE PATH "" FORCE)
set(BGDN_PS4_PSB "$PSB")
set(BGDN_PS4_SDLGPU "$GPU")
set(BGDN_PS4_GLSLANG "$G/libglslang-default-resource-limits.a" "$G/libSPIRV.a" "$G/libglslang.a" "$G/libMachineIndependent.a" "$G/libGenericCodeGen.a")
include("$HERE/ps4_vulkan.cmake")
EOF
cat > "$OUT/bgdn-ps4-vulkan.env" <<EOF
# generado por scripts/bgd3/native/ps4_vulkan/build.sh
export BGD_PS4_KIT="$BGD_PS4_KIT"
export OPENORBIS="$OPENORBIS"
. "$HERE/env.sh"
EOF
echo "listo: $OUT"
