#!/bin/bash
# compare_wine.sh <x86_64-w64-mingw32|i686-w64-mingw32> <dir de trabajo> [prg...]
# Compara, para cada test de scripts/bgd3/native/tests (o los .prg indicados), la salida de:
#   REF  bgdi de Linux (build/linux-gnu)            sobre el .dcb3
#   WIN  bgdi.exe cruzado con mingw, bajo wine      sobre el mismo .dcb3
#   NAT  el C de `bgd3c -t c` compilado con mingw    y ejecutado bajo wine
# Necesita: build/<triplete> ya compilado (./build.sh windows|windows32), wine y xvfb-run. Prefijo de wine propio (no toca ~/.wine).
# Las diferencias de fin de linea (CRLF) se normalizan. Temporales en <dir de trabajo>.
R=$(cd "$(dirname "$0")/../../.." && pwd)
# (wine deja wineserver vivo unos segundos y retiene los pipes: se redirige a fichero y se mata con wineserver -k)
# un solo servidor X virtual para toda la sesion (arrancar uno por proceso hace la comparacion muy lenta)
if [ -z "$BGD_IN_XVFB" ]; then exec env -u WAYLAND_DISPLAY BGD_IN_XVFB=1 SDL_VIDEODRIVER=x11 SDL_AUDIODRIVER=dummy xvfb-run -a -s "-screen 0 1024x768x24" "$0" "$@"; fi
T=${1:?triplete}; W=$(realpath -m "${2:?dir de trabajo}"); shift 2
L=$R/build/linux-gnu; M=$R/build/$T
case $T in x86_64*) PFX=$R/tmp/cross/wineprefix_x64; ARCH=win64;; *) PFX=$R/tmp/cross/wineprefix_x64; ARCH=win64;; esac
mkdir -p "$W/run" "$(dirname "$PFX")"; fail=0; n=0
RUN="$W/run"
cp -n $M/bin/*.exe $M/bin/*.dll "$RUN/" 2>/dev/null
"$R/scripts/bgd3/cross/mingw_deps.sh" "$T" "$RUN" >/dev/null 2>&1
export WINEPREFIX=$PFX WINEARCH=$ARCH WINEDEBUG=-all WINEDLLOVERRIDES="mscoree,mshtml=" BGD_ROOT=$R
export SDL_AUDIODRIVER=dummy
XV=(env)
filtra() { tr -d '\r' | grep -v "not found, ignored\|^INFO:\|MESA\|^XIO\|X connection\|after .* requests\|^wine:\|fixme:"; }
for f in "${@:-$R/scripts/bgd3/native/tests/*.prg}"; do for p in $f; do
  b=$(basename "$p" .prg); cp "$p" "$W/$b.prg"; n=$((n+1))
  (cd "$W" && LD_LIBRARY_PATH=$L/bin $L/bin/bgd3c "$b.prg" >/dev/null 2>&1 && LD_LIBRARY_PATH=$L/bin $L/bin/bgd3c -t c "$b.prg" >/dev/null 2>"$b.cerr") || { echo "NO COMPILA $b"; fail=$((fail+1)); continue; }
  ${T}-gcc -O2 -w -I$R/bgdcore/include -I$M/bgdcore/include "$W/$b.c" -o "$RUN/$b.exe" -L$M/bin -lbgd3core -lm 2>"$W/$b.gcc" || { echo "MINGW-GCC FALLA $b"; head -3 "$W/$b.gcc"; fail=$((fail+1)); continue; }
  LD_LIBRARY_PATH=$L/bin timeout 20 "${XV[@]}" $L/bin/bgd3i "$W/$b.dcb3" 2>&1 | filtra > "$W/$b.ref"
  (cd "$W" && timeout 60 wine "$RUN/bgd3i.exe" "$b.dcb3" > "$W/$b.win.raw" 2>&1; wineserver -k 2>/dev/null; filtra < "$W/$b.win.raw" > "$W/$b.win")
  (cd "$W" && timeout 60 wine "$RUN/$b.exe" > "$W/$b.nat.raw" 2>&1; wineserver -k 2>/dev/null; filtra < "$W/$b.nat.raw" > "$W/$b.nat")
  r=IGUAL; diff -q "$W/$b.ref" "$W/$b.win" >/dev/null || r="DIFIERE-bgdi.exe"; diff -q "$W/$b.ref" "$W/$b.nat" >/dev/null || r="$r DIFIERE-nativo.exe"
  echo "$r $b"; [ "$r" = IGUAL ] || { fail=$((fail+1)); diff "$W/$b.ref" "$W/$b.win" | head -4; diff "$W/$b.ref" "$W/$b.nat" | head -4; }
done; done
echo "$n programas, fallos=$fail"; [ $fail = 0 ]
