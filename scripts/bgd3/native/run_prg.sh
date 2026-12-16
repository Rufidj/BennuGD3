#!/bin/bash
# Uso: [BGD_BUILD=<build>] run_prg.sh programa.prg   (deja NOMBRE.c y NOMBRE.nat junto al .prg, al lado de res/)
# Genera el C con `bgd3c -t c`, lo compila contra libbgd3core y lo ejecuta desde la carpeta del .prg (para que encuentre res/...).
set -e
ROOT=$(cd "$(dirname "$0")/../../.." && pwd); B=${BGD_BUILD:-$ROOT/build/linux-gnu}
PRG=$(readlink -f "$1"); OUT=$(dirname "$PRG")
N=$(basename "$PRG" .prg)
export LD_LIBRARY_PATH=$B/bin
(cd "$(dirname "$PRG")" && $B/bin/bgd3c -t c -o "$OUT/$N.c" "$PRG") 2>&1 | grep -a "bgdc -t\|rror" || true
gcc -O2 -fwrapv -w -I$ROOT/bgdcore/include -I$B/bgdcore/include "$OUT/$N.c" -o "$OUT/$N.nat" -L$B/bin -lbgd3core -lm -Wl,-rpath,$B/bin
echo "C:   $OUT/$N.c"; echo "bin: $OUT/$N.nat"
cd "$(dirname "$PRG")" && exec "$OUT/$N.nat"
