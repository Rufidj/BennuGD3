#!/bin/bash
# Prueba servidor+cliente (ping/pong) TCP y UDP con los programas de examples/ (o games/) traducidos a C.
# Uso: net_pair.sh <dir de trabajo nuevo>   -> imprime OK/FALLA por protocolo
R=$(cd "$(dirname "$0")/../../.." && pwd); B=${BGD_BUILD:-$R/build/linux-gnu}; W=${1:?uso: net_pair.sh <dir de trabajo>}; mkdir -p "$W"; W=$(cd "$W" && pwd)
src=$(dirname "$(find $R/examples $R/games -name server_tcp.prg | head -1)")
for k in tcp udp; do
  for r in server client; do
    ( cd $src && LD_LIBRARY_PATH=$B/bin $B/bin/bgd3c -t c -o $W/${r}_$k.c ${r}_$k.prg > $W/${r}_$k.bgdc 2>&1 )
    gcc -O1 -fwrapv -w -I$R/bgdcore/include -I$B/bgdcore/include $W/${r}_$k.c -o $W/${r}_$k -L$B/bin -lbgd3core -lm -Wl,-rpath,$B/bin || { echo "FALLA $k: no compila $r"; continue 2; }
  done
  # el servidor TCP/UDP escucha en 12345: cada protocolo en su turno
  ( cd $src; unset WAYLAND_DISPLAY; export SDL_AUDIODRIVER=dummy
    timeout 20 $W/server_$k > $W/server_$k.out 2>&1 & S=$!
    sleep 2
    timeout 15 $W/client_$k > $W/client_$k.out 2>&1; echo "salida=$?" >> $W/client_$k.out
    sleep 1; kill $S 2>/dev/null; sleep 0.5; kill -0 $S 2>/dev/null && kill -9 $S )
  if grep -q "Server response: Pong" $W/client_$k.out && grep -q "Message from client: ping" $W/server_$k.out; then echo "OK $k"; else echo "FALLA $k (ver $W)"; fi
done
