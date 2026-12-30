#!/bin/sh
# Prepara BGD_PS4_KIT en un equipo nuevo: ps4-kit (nuestro fork), sysroot, libc++, Mesa y glslang.
# Tarda bastante y descarga mas de 1 GB. Requisitos: los de ps4-kit (clang/lld/llvm 21, cmake, ninja, meson...).
set -e
HERE=$(cd "$(dirname "$0")" && pwd); ROOT=$(cd "$HERE/../../../.." && pwd)
. "$HERE/env.sh"
mkdir -p "$BGD_PS4_KIT/tools" "$PSB"
for t in clang-$CLANG_VER clang++-$CLANG_VER ld.lld-$CLANG_VER llvm-ar-$CLANG_VER llvm-ranlib-$CLANG_VER llvm-strip-$CLANG_VER; do
    command -v $t >/dev/null && continue
    n=${t%-$CLANG_VER}
    src=/usr/lib/llvm$CLANG_VER/bin/$n
    [ -x "$src" ] || src=$OPENORBIS/bin/$n          # sin lld del sistema vale el del toolchain
    [ -x "$src" ] || { echo "falta $t (instalar llvm/clang/lld $CLANG_VER)" >&2; exit 1; }
    ln -sfn "$src" "$BGD_PS4_KIT/tools/$t"
done
if [ ! -d "$PS4_KIT_DIR" ]; then
    # Our fork of iHaiDeeZ/ps4-kit, branch bgd3. vendor/patches/ps4-kit-bgd3.patch keeps the same changes over 9c4db0d
    git clone https://github.com/SplinterGU/ps4-kit "$PS4_KIT_DIR"
    git -C "$PS4_KIT_DIR" checkout f5b45116d96c0ce59188d4493c6b0112008c4d81
fi
chmod +x "$PS4_KIT_DIR"/toolchain/*.sh "$PS4_KIT_DIR"/gpu/*.sh "$PS4_KIT_DIR"/scripts/*.sh   # vienen sin permiso de ejecucion
bash "$PS4_KIT_DIR/toolchain/build-libcxx.sh"      # tambien prepara el sysroot
cp "$OPENORBIS/usr/lib/libz.a" "$PS4_SYSROOT/lib/"   # la usa la cache de shaders de Mesa
bash "$PS4_KIT_DIR/gpu/build-mesa.sh"
G=$PSB/src/glslang
[ -d "$G" ] || git clone --depth 1 --branch 16.6.0 https://github.com/KhronosGroup/glslang "$G"
cmake -S "$G" -B "$PSB/build/glslang" -DCMAKE_TOOLCHAIN_FILE="$PS4_KIT_DIR/toolchain/ps4-kit-toolchain.cmake" \
      -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$BGD_PS4_KIT/glslang" -DENABLE_OPT=OFF -DENABLE_HLSL=OFF \
      -DENABLE_GLSLANG_BINARIES=OFF -DGLSLANG_TESTS=OFF
cmake --build "$PSB/build/glslang" --target install
echo "listo: $BGD_PS4_KIT"
