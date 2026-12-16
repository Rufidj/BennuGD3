#!/bin/bash
# Pasa programas por `bgd3c -t c`, compila el C con -fsanitize=alignment,undefined y comprueba (1) que no hay "runtime error" de UBSan
# (accesos desalineados a variables del programa: un BYTE seguido de un STRING deja el hueco de 64 bits en un desplazamiento impar)
# y (2) que la salida es igual que la de bgdi. Solo se instrumenta el codigo generado y las cabeceras de bgdcore; libbgd3core no.
# Se compila con -fwrapv: en BGD los enteros dan la vuelta (complemento a dos) y el desbordamiento con signo de C seria comportamiento indefinido.
# Uso: ubsan.sh <dir de trabajo> [prg...]   (por defecto scripts/bgd3/native/tests/*.prg). BGD_BUILD=<dir de build> usa otro build.
R=$(cd "$(dirname "$0")/../../.." && pwd); B=${BGD_BUILD:-$R/build/linux-gnu}; W=${1:?uso: ubsan.sh <dir de trabajo> [prg...]}; shift
SRC=${BGD_SRC:-$R}      # fuentes (cabeceras) que corresponden al build usado
mkdir -p "$W"; fail=0; n=0
XV=(); command -v xvfb-run >/dev/null && XV=(env -u WAYLAND_DISPLAY SDL_VIDEODRIVER=x11 SDL_AUDIODRIVER=dummy xvfb-run -a -s "-screen 0 1024x768x24")
export SDL_AUDIODRIVER=dummy
for f in "${@:-$R/scripts/bgd3/native/tests/*.prg}"; do for p in $f; do
  b=$(basename "$p" .prg); cp "$p" "$W/$b.prg"; n=$((n+1))
  (cd "$W" && LD_LIBRARY_PATH=$B/bin $B/bin/bgd3c "$b.prg" >/dev/null 2>&1 && LD_LIBRARY_PATH=$B/bin $B/bin/bgd3c -t c "$b.prg" >/dev/null 2>"$b.cerr") || { echo "NO COMPILA $b"; head -3 "$W/$b.cerr"; fail=1; continue; }
  gcc -O1 -g -w -fwrapv -fsanitize=alignment,undefined -fno-omit-frame-pointer -I$SRC/bgdcore/include -I$B/bgdcore/include "$W/$b.c" -o "$W/$b.ub" -L$B/bin -lbgd3core -lm -Wl,-rpath,$B/bin 2>"$W/$b.gcc" || { echo "GCC FALLA $b"; head -3 "$W/$b.gcc"; fail=1; continue; }
  LD_LIBRARY_PATH=$B/bin timeout 20 "${XV[@]}" $B/bin/bgd3i "$W/$b.dcb3" 2>&1 | grep -v "not found, ignored\|^INFO:" > "$W/$b.ref"
  timeout 20 "${XV[@]}" "$W/$b.ub" > "$W/$b.uout" 2>&1
  ne=$(grep -c "runtime error" "$W/$b.uout")
  grep -v "runtime error\|^0x[0-9a-f]*: note\|^ *\^\|^ [0-9a-f][0-9a-f] " "$W/$b.uout" > "$W/$b.out"
  if [ "$ne" != 0 ]; then echo "UBSAN $b: $ne errores"; grep "runtime error" "$W/$b.uout" | sed 's/0x[0-9a-f]*//' | sort | uniq -c | sort -rn | head -4; fail=1
  elif diff -q "$W/$b.ref" "$W/$b.out" >/dev/null; then echo "LIMPIO $b"; else echo "DIFIERE $b"; diff "$W/$b.ref" "$W/$b.out" | head -5; fail=1; fi
done; done
echo "$n programas, fallos=$fail"; exit $fail
