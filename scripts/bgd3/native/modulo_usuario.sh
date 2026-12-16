#!/bin/bash
# Prueba del modulo de usuario vec2 (funciones propias en C + libreria externa libmini) en los dos destinos de bgdc:
#   DCB (bgdi carga libmod3_vec2.so)  y  C nativo (bgd3c -t c --project: CMake, make y gcc a mano).
# Ejemplo: examples/24-user-module. Uso: modulo_usuario.sh [carpeta-de-salida]     BIN=<carpeta con bgd3c/bgd3i/libbgdrtm/libbgd3core> (por defecto build/linux-gnu/bin)
#      ROOT=<raiz de bgd3> (por defecto, la del script)
set -u
ROOT="${ROOT:-$(cd "$(dirname "$0")/../../.." && pwd)}"
HERE="$ROOT/examples/24-user-module"
BIN="${BIN:-$ROOT/build/linux-gnu/bin}"
OUT="${1:-$ROOT/tmp/modulo_usuario_$(date +%Y%m%d_%H%M%S)}"
mkdir -p "$OUT"; OUT="$(cd "$OUT" && pwd)"
export LD_LIBRARY_PATH="$OUT:$BIN"
export SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=dummy
fail=0; ok() { echo "OK   $*"; }; ko() { echo "FALLA $*"; fail=1; }

# 1. libreria externa (la del tercero): libmini.a
mkdir -p "$HERE/extlib/lib"
gcc -O2 -fPIC -I"$HERE/extlib/include" -c "$HERE/extlib/src/mini.c" -o "$OUT/mini.o" && ar rcs "$HERE/extlib/lib/libmini.a" "$OUT/mini.o" && ok "libmini.a" || ko "libmini.a"

# 2. modulo para bgdi: libmod3_vec2.so (con la libreria externa dentro)
gcc -O2 -fPIC -shared -DUSE_SDL2_GPU=1 -I"$ROOT/bgdapps/include" -I"$ROOT/bgdapps/bgdrtm" -I"$ROOT/bgdcore/include" -I"$HERE" -I"$HERE/extlib/include" \
    "$HERE/libmod_vec2.c" "$HERE/vec2.c" -L"$HERE/extlib/lib" -lmini -L"$BIN" -lbgd3rtm -lm -o "$OUT/libmod3_vec2.so" 2> "$OUT/mod.log" && ok "libmod3_vec2.so" || { ko "libmod3_vec2.so (ver $OUT/mod.log)"; cat "$OUT/mod.log" | head; }

cd "$HERE"
# 3. DCB
"$BIN/bgd3c" vec2_demo.prg -o "$OUT/vec2_demo.dcb3" > "$OUT/bgdc_dcb.log" 2>&1 && ok "bgdc (DCB)" || { ko "bgdc (DCB)"; tail -3 "$OUT/bgdc_dcb.log"; }
"$BIN/bgd3i" "$OUT/vec2_demo.dcb3" > "$OUT/out_dcb.txt" 2>&1; cat "$OUT/out_dcb.txt"

# 4. C nativo: proyecto + CMake
BGDCORE_OPT=()
[ -n "${BGDCORE_ROOT:-}" ] && BGDCORE_OPT=(--bgdcore "$BGDCORE_ROOT")
"$BIN/bgd3c" -t c --project "$OUT/project" "${BGDCORE_OPT[@]}" vec2_demo.prg > "$OUT/bgdc_c.log" 2>&1 && ok "bgd3c -t c --project" || { ko "bgd3c -t c --project"; tail -5 "$OUT/bgdc_c.log"; }
echo "--- directivas volcadas al CMakeLists.txt:"; sed -n '/directivas de los modulos/,/^# --- el programa/p' "$OUT/project/CMakeLists.txt" | grep -v "^set(\|^find_package" | head -20
( cd "$OUT/project" && cmake -S . -B build > "$OUT/cmake.log" 2>&1 && cmake --build build >> "$OUT/cmake.log" 2>&1 ) && ok "cmake build" || { ko "cmake build"; tail -8 "$OUT/cmake.log"; }
"$OUT/project/build/vec2_demo" > "$OUT/out_cmake.txt" 2>&1
( cd "$OUT/project" && make > "$OUT/make.log" 2>&1 ) && ok "make" || { ko "make"; tail -5 "$OUT/make.log"; }
"$OUT/project/vec2_demo" > "$OUT/out_make.txt" 2>&1
CMD="$(grep -A1 'gcc a mano' "$OUT/project/README-build.txt" | tail -1 | sed 's/^ *//; s/-o vec2_demo/-o vec2_demo_manual/')"
( cd "$OUT/project" && eval "$CMD" > "$OUT/gcc.log" 2>&1 ) && ok "gcc a mano" || { ko "gcc a mano"; tail -5 "$OUT/gcc.log"; }
"$OUT/project/vec2_demo_manual" > "$OUT/out_gcc.txt" 2>&1

# 5. Windows (opcional): mingw-w64 + libbgd3core para Windows (BGDCORE_ROOT_WINDOWS=<prefijo>) + wine
if [ -n "${BGDCORE_ROOT_WINDOWS:-}" ] && command -v x86_64-w64-mingw32-gcc > /dev/null && command -v wine > /dev/null; then
    mkdir -p "$HERE/extlib/lib-windows"
    x86_64-w64-mingw32-gcc -O2 -I"$HERE/extlib/include" -c "$HERE/extlib/src/mini.c" -o "$OUT/mini_win.o" && x86_64-w64-mingw32-ar rcs "$HERE/extlib/lib-windows/libmini.a" "$OUT/mini_win.o" && ok "libmini.a (windows)" || ko "libmini.a (windows)"
    "$BIN/bgd3c" -t c --project "$OUT/project_win" --platform windows --bgdcore "$BGDCORE_ROOT_WINDOWS" vec2_demo.prg > "$OUT/bgdc_win.log" 2>&1 && ok "bgdc --platform windows" || ko "bgdc --platform windows"
    ( cd "$OUT/project_win" && ./build-windows.sh > "$OUT/cmake_win.log" 2>&1 ) && ok "cmake + mingw-w64: vec2_demo.exe" || { ko "build windows"; tail -5 "$OUT/cmake_win.log"; }
    ( export WINEPREFIX="${WINEPREFIX:-$OUT/wineprefix}" WINEDEBUG=-all WINEDLLOVERRIDES="mscoree,mshtml=" SDL_AUDIODRIVER=dummy
      GPU_WIN="${SDL_GPU_BIN_WINDOWS:-$ROOT/vendor/sdl-gpu/build/x86_64-w64-mingw32/SDL_gpu-MINGW/bin}"     # libSDL2_gpu.dll
      export WINEPATH="Z:\\usr\\x86_64-w64-mingw32\\bin;Z:$(echo "$BGDCORE_ROOT_WINDOWS/bin" | sed 's#/#\\#g');Z:$(echo "$GPU_WIN" | sed 's#/#\\#g')"
      cd "$OUT/project_win/build-windows-x86_64" && timeout 120 xvfb-run -a wine ./vec2_demo.exe 2> /dev/null | tr -d '\r' > "$OUT/out_wine.txt" )
    if diff -q "$OUT/out_dcb.txt" "$OUT/out_wine.txt" > /dev/null; then ok "salida windows (wine) == bgdi"; else ko "salida windows distinta de bgdi"; diff "$OUT/out_dcb.txt" "$OUT/out_wine.txt" | head -5; fi
else
    echo "(Windows omitido: define BGDCORE_ROOT_WINDOWS y ten mingw-w64 y wine)"
fi

for k in cmake make gcc; do
    if diff -q "$OUT/out_dcb.txt" "$OUT/out_$k.txt" > /dev/null; then ok "salida $k == bgdi"; else ko "salida $k distinta de bgdi"; diff "$OUT/out_dcb.txt" "$OUT/out_$k.txt" | head -5; fi
done
[ $fail = 0 ] && echo "TODO OK ($OUT)" || echo "HAY FALLOS ($OUT)"
exit $fail
