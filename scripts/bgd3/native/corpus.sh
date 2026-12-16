#!/bin/bash
# Resumen de lo que aun no traduce `bgd3c -t c`: compila a C todos los .prg de examples/ y games/ y cuenta los mensajes distintos
# (uno por programa). Uso: corpus.sh <dir de trabajo>
R=$(cd "$(dirname "$0")/../../.." && pwd); B=${BGD_BUILD:-$R/build/linux-gnu}; W=${1:?uso: corpus.sh <dir de trabajo>}; mkdir -p "$W"; W=$(cd "$W" && pwd); W=$(cd "$W" && pwd)
ok=0; tot=0
for f in $R/examples/*/*.prg $R/games/*/*.prg; do
  [ -f "$f" ] || continue; tot=$((tot+1)); d=$(dirname "$f"); b=$(basename "$f" .prg)
  msg=$(cd "$d" && LD_LIBRARY_PATH=$B/bin timeout 60 $B/bin/bgd3c -t c -o "$W/$b.c" "$b.prg" 2>&1 | grep -E "^bgd3c -t c:|error" | grep -v "error(es)" | sed -E 's/\(proceso [0-9]+ [^)]*\)//; s/ \(proceso [0-9]+\)//' )
  if [ -z "$msg" ]; then ok=$((ok+1)); echo "OK  $f" >> "$W/lista.txt"; else echo "$msg" | sort -u | head -3 | sed "s|^|$(basename $d)/$b: |"; fi
done > "$W/errores.txt"
gok=0; gtot=0; : > "$W/gcc_fallos.txt"
for c in "$W"/*.c; do [ -f "$c" ] || continue; gtot=$((gtot+1))
  if gcc -O0 -fwrapv -w -I$R/bgdcore/include -I$B/bgdcore/include "$c" -o /dev/null -L$B/bin -lbgd3core -lm 2> "${c%.c}.gcc"; then gok=$((gok+1)); else echo "$(basename $c): $(grep -m1 error "${c%.c}.gcc" | cut -c1-150)" >> "$W/gcc_fallos.txt"; fi
done
echo "traducen: $ok de $tot; gcc compila y enlaza: $gok de $gtot (fallos en $W/gcc_fallos.txt)"; sed -E 's/^[^:]*: //' "$W/errores.txt" | sort | uniq -c | sort -rn | head -40
