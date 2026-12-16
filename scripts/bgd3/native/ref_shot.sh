#!/bin/bash
# Captura de referencia con bgdi (DCB) de un programa de examples/ o games/. Uso: ref_shot.sh <grupo/dir> <prg sin extension> [segundos]
R=$(cd "$(dirname "$0")/../../.." && pwd); B=${BGD_BUILD:-$R/build/linux-gnu}/bin; D=$R/$1; N=$2; S=${3:-6}; O=$R/tmp/native/ref; mkdir -p $O
export LD_LIBRARY_PATH=$B
(cd $D && $B/bgdc -o $O/$N.dcb $N.prg >/dev/null 2>&1)
cat > $O/run_$N.sh <<EOF
#!/bin/bash
unset WAYLAND_DISPLAY; export SDL_VIDEODRIVER=x11 SDL_AUDIODRIVER=dummy LD_LIBRARY_PATH=$B
cd $D
$B/bgdi $O/$N.dcb > $O/$N.out 2>&1 &
P=\$!; sleep $S; import -window root $O/$N.png; kill -9 \$P
EOF
chmod +x $O/run_$N.sh; timeout 60 xvfb-run -a -s "-screen 0 1024x768x24" $O/run_$N.sh
echo "colores: $(magick $O/$N.png -format %k info:)"; head -3 $O/$N.out
