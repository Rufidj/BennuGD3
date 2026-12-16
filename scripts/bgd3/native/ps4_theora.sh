#!/bin/bash
# libtheora (solo el decodificador) para PS4: PacBrew no la publica. La instala dentro del toolchain.
# Uso: OPENORBIS=<toolchain> ps4_theora.sh <fuentes de libtheora-1.1.1> <dir de trabajo>
set -e
src=$(cd "$1" && pwd); mkdir -p "$2"; work=$(cd "$2" && pwd)
: "${OPENORBIS:=/opt/pacbrew/ps4/openorbis}"
export OPENORBIS OO_PS4_TOOLCHAIN=$OPENORBIS
cat > "$work/CMakeLists.txt" <<CM
cmake_minimum_required(VERSION 3.10)
project(theoradec C)
set(S "$src/lib")
add_library(theoradec STATIC \${S}/apiwrapper.c \${S}/bitpack.c \${S}/decapiwrapper.c \${S}/decinfo.c \${S}/decode.c \${S}/dequant.c
            \${S}/fragment.c \${S}/huffdec.c \${S}/idct.c \${S}/info.c \${S}/internal.c \${S}/quant.c \${S}/state.c
            \${S}/cpu.c \${S}/x86/mmxidct.c \${S}/x86/mmxfrag.c \${S}/x86/mmxstate.c \${S}/x86/x86state.c)
# ensamblador x86 de libtheora (lo que hace su configure en x86_64)
target_compile_definitions(theoradec PRIVATE OC_X86_ASM OC_X86_64_ASM)
target_include_directories(theoradec PRIVATE "$src/include" "\${S}" "$OPENORBIS/usr/include")
CM
cmake -S "$work" -B "$work/build" -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE="$OPENORBIS/cmake/ps4.cmake" > "$work/cmake.log"
cmake --build "$work/build" -j8 >> "$work/cmake.log"
p=$OPENORBIS/usr
mkdir -p "$p/include/theora" "$p/lib/pkgconfig"
cp "$src/include/theora/codec.h" "$src/include/theora/theora.h" "$src/include/theora/theoradec.h" "$p/include/theora/"
cp "$work/build/libtheoradec.a" "$p/lib/"
cat > "$p/lib/pkgconfig/theoradec.pc" <<PC
prefix=/usr
libdir=\${prefix}/lib
includedir=\${prefix}/include

Name: theoradec
Description: decodificador Theora
Version: 1.1.1
Requires: ogg
Libs: -L\${libdir} -ltheoradec
Cflags: -I\${includedir}
PC
echo "instalado en $p/lib/libtheoradec.a"
