#!/bin/sh
# glslang (compila los shaders en tiempo de ejecucion) y cabeceras de Vulkan para una plataforma cruzada.
# Uso: build-glslang.sh <triplete> [opciones de cmake: toolchain...]. Deja todo en vendor/glslang/.
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
T=$1; shift
D=$HERE/glslang
[ -d "$D/src" ] || git clone --depth 1 --branch 16.6.0 https://github.com/KhronosGroup/glslang "$D/src"
mkdir -p "$D/include"
[ -d "$D/include/vulkan" ] || cp -r /usr/include/vulkan /usr/include/vk_video "$D/include/"
[ -f "$D/$T/lib/cmake/glslang/glslang-config.cmake" ] && exit 0
cmake -S "$D/src" -B "$D/build/$T" -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$D/$T" -DENABLE_OPT=OFF -DENABLE_HLSL=OFF \
      -DENABLE_GLSLANG_BINARIES=OFF -DGLSLANG_TESTS=OFF -DCMAKE_POSITION_INDEPENDENT_CODE=ON -DBUILD_SHARED_LIBS=OFF "$@"
cmake --build "$D/build/$T" --target install -j"$(nproc)"
