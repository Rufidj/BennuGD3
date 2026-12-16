#!/bin/bash
# Arranca cada paquete de release/native bajo xvfb unos segundos y resume: si cae (senal), si la pantalla es negra, y la primera linea de stderr.
# Los pares server_tcp/client_tcp y server_udp/client_udp se prueban juntos (ping/pong): se lanza el servidor, luego el cliente, y se
# comprueba "Message from client: ping" en el servidor y "Server response: Pong" en el cliente.
# Uso: smoke_pkgs.sh [nombre ...]   (salida en tmp/native/smoke/)
R=$(cd "$(dirname "$0")/../../.." && pwd); P=${PKGDIR:-$R/release/native}; O=${SMOKEDIR:-$R/tmp/native/smoke}; mkdir -p $O
names=("$@"); [ ${#names[@]} -eq 0 ] && names=($(ls $P | grep -v "\.zip$"))
pair_names=()
for k in tcp udp; do
  s_="server_$k"; c_="client_$k"; [ -x $P/$s_/start.sh ] && [ -x $P/$c_/start.sh ] || continue
  want=0; for n in "${names[@]}"; do [ "$n" = $s_ -o "$n" = $c_ ] && want=1; done; [ $want = 1 ] || continue
  pair_names+=($s_ $c_)
  cat > $O/run_pair_$k.sh <<EOF
#!/bin/bash
unset WAYLAND_DISPLAY LD_LIBRARY_PATH; export SDL_VIDEODRIVER=x11 SDL_AUDIODRIVER=dummy
$P/$s_/start.sh > $O/$s_.out 2>&1 &
S=\$!
sleep 2
timeout 15 $P/$c_/start.sh > $O/$c_.out 2>&1; echo "salida=\$?" >> $O/$c_.out
sleep 1; pkill -9 -P \$S 2>/dev/null; kill -9 \$S 2>/dev/null
EOF
  chmod +x $O/run_pair_$k.sh
  timeout 60 xvfb-run -a -s "-screen 0 1024x768x24" $O/run_pair_$k.sh >/dev/null 2>&1
  if grep -q "Server response: Pong" $O/$c_.out && grep -q "Message from client: ping" $O/$s_.out; then r=OK; else r="FALLA"; fi
  printf "%-22s %-10s %-7s %s\n" "par $k" "$r" "-" "$s_ + $c_ (ping/pong)"
done
for n in "${names[@]}"; do
  for q in "${pair_names[@]}"; do [ "$n" = "$q" ] && continue 2; done
  d=$P/$n; [ -x $d/start.sh ] || continue
  cat > $O/run_$n.sh <<EOF
#!/bin/bash
unset WAYLAND_DISPLAY LD_LIBRARY_PATH; export SDL_VIDEODRIVER=x11 SDL_AUDIODRIVER=dummy
$d/start.sh > $O/$n.out 2>&1 &
P=\$!
sleep 6
if kill -0 \$P 2>/dev/null; then echo vivo > $O/$n.st; import -window root $O/$n.png 2>/dev/null; else wait \$P; echo "salio \$?" > $O/$n.st; fi
pkill -9 -P \$P 2>/dev/null; kill -9 \$P 2>/dev/null
EOF
  chmod +x $O/run_$n.sh
  timeout 40 xvfb-run -a -s "-screen 0 1024x768x24" $O/run_$n.sh >/dev/null 2>&1
  st=$(cat $O/$n.st 2>/dev/null); col="-"
  if [ -f $O/$n.png ]; then col=$(magick $O/$n.png -format %k info: 2>/dev/null); [ "${col:-1}" -gt 1 ] && col="imagen" || col="NEGRA"; fi
  printf "%-22s %-10s %-7s %s\n" "$n" "$st" "$col" "$(grep -m1 -i 'error\|fail\|segm' $O/$n.out | cut -c1-90)"
done
