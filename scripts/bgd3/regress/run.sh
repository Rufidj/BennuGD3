#!/bin/bash
# Arnes de regresion de la capa BGD. Cada .prg se compila con el bgdc de REFERENCIA (master) y ese MISMO .dcb se ejecuta con
# el bgdi de referencia y con el bgd3i: la salida debe ser identica. Ademas se compila con bgd3c y se ejecuta.
# Si junto al .prg hay un <nombre>.expected, bgd3 se compara con esos valores y no con BGD2 (figuras: BGD3 dibuja los
# extremos en su sitio y BGD2 no). Para rehacerlos tras un cambio de dibujo verificado: copiar new.out sobre el .expected.
# Uso: scripts/bgd3/regress/run.sh <directorio-de-trabajo> [prg...]      (usa xvfb-run si esta; si no, necesita display)
# No borra nada: cada ejecucion trabaja en un subdirectorio nuevo (run.XXXXXX) del directorio indicado.
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../../.." && pwd)"
MAIN="${BGD2_MAIN:-$HOME/bennugd2}"
W=${1:?falta el directorio de trabajo}; shift
mkdir -p "$W"; W="$(cd "$W" && pwd)"
REF="$ROOT/build/ref/src/build/linux-gnu/bin"
NEW="${BGD_NEW:-$ROOT/build/linux-gnu}/bin"
[ -x "$REF/bgdi" ] || { echo "falta la referencia: scripts/bgd3/make_reference.sh"; exit 2; }
[ -x "$NEW/bgd3i" ] || { echo "falta compilar bgd3: ./build.sh linux"; exit 2; }
ASSETS="games/bgd2-columns/numbers.fpg games/bgd2-columns/columns.fnt games/BGD2-BubbleBobble/map/score.map"
export vblank_mode=0 __GL_SYNC_TO_VBLANK=0 SDL_AUDIODRIVER=dummy
# OpenGL por software en una pantalla virtual: con la GPU real, leer la pantalla (screen_get) no es determinista
export LIBGL_ALWAYS_SOFTWARE=1
# Xvfb no presenta con Vulkan: bgd3 caeria a OpenGL con un aviso en la salida; ademas los valores esperados son de OpenGL
export VIDEO_RENDERER=opengl
if [ -z "$BGD_REGRESS_XVFB" ] && command -v xvfb-run >/dev/null 2>&1; then
    exec env BGD_REGRESS_XVFB=1 xvfb-run -a -s "-screen 0 1280x720x24" "$HERE/run.sh" "$W" "${@}"
fi
unset WAYLAND_DISPLAY; export SDL_VIDEODRIVER=x11
W=$(mktemp -d "$W/run.XXXXXX") || exit 2
echo "trabajo: $W"
fail=0; total=0
list=("$@"); [ ${#list[@]} = 0 ] && list=("$HERE"/*.prg)

# SDL_JOYDEVICEADDED/REMOVED: traza de depuracion de libbginput (BGD2) cuando hay un mando real conectado; no es salida del programa
clean() { grep -avE '^(INFO|WARN|DEBUG|ATTENTION):|^MESA: |^Note: you can probably enable DRI3|^Name +:|^Software Render|^Hardware Accel|^Vsync Present|^Rendering to|^Max Texture|^Supported Texture|^SDL_PIXELFORMAT|^SDL_JOYDEVICE(ADDED|REMOVED)$|^WARNING: lib(bggfx|sdlhandler|bginput)\.so not found, ignored|^$'; }
# "// INPUT: orden; orden; ..." en el .prg: eventos reales (xdotool) enviados a la ventana cuando el programa imprime READY.
# mouse X Y (relativo a la ventana), mousedown/mouseup/click N, keydown/keyup K, wait
inject() {   # fichero-salida script
    local i wid cmd arg
    for i in $(seq 1 100); do grep -q '^READY' "$1" 2>/dev/null && break; sleep 0.1; done
    wid=$(xdotool search --onlyvisible --name . 2>/dev/null | tail -1)
    [ -n "$wid" ] && { xdotool windowfocus "$wid" 2>/dev/null; xdotool mousemove --window "$wid" 5 5; }
    sleep 0.3
    IFS=';' read -ra cmds <<< "$2"
    for cmd in "${cmds[@]}"; do
        read -r cmd arg <<< "$cmd"
        case $cmd in
            wait)  sleep 0.25 ;;
            mouse) xdotool mousemove --window "$wid" $arg ;;
            *)     xdotool $cmd $arg ;;
        esac
    done
}
run() {   # bin dcb dir salida [script de entrada]
    : > "$4.raw"
    (cd "$3" && LD_LIBRARY_PATH="$1" exec stdbuf -oL timeout -s KILL 60 "$([ -x "$1/bgd3i" ] && echo "$1/bgd3i" || echo "$1/bgdi")" "$2" > "$4.raw" 2>&1) &
    local pid=$!
    [ -n "$5" ] && inject "$4.raw" "$5"
    wait $pid; echo "salida $?" >> "$4.raw"
    clean < "$4.raw" > "$4"
}

for prg in "${list[@]}"; do
    name=$(basename "$prg" .prg); total=$((total + 1))
    # "// EMBED: f1 f2" en el .prg: se empaquetan en el .dcb (bgdc -f). Se compila en <lado>/ y se ejecuta en <lado>/run/,
    # donde esos ficheros no estan: solo pueden leerse del .dcb
    embed=$(sed -n 's#^// EMBED: ##p' "$prg"); opts=()
    [ -n "$embed" ] && opts=(-f $embed)          # -f consume los argumentos siguientes: van despues del .prg
    for side in ref new newc; do
        d="$W/$name/$side"; mkdir -p "$d/run"; cp "$prg" "$d/$name.prg"
        for a in $ASSETS; do [ -f "$MAIN/$a" ] && cp "$MAIN/$a" "$d/"; done
        cp "$HERE/datos.txt" "$HERE"/*.wav "$d/"
        for f in "$d"/*; do
            [ -f "$f" ] || continue
            case " $embed $name.prg " in *" $(basename "$f") "*) ;; *) cp "$f" "$d/run/" ;; esac
        done
    done
    (cd "$W/$name/ref" && LD_LIBRARY_PATH="$REF" "$REF/bgdc" "$name.prg" "${opts[@]}" > bgdc.log 2>&1)
    if [ ! -f "$W/$name/ref/$name.dcb" ]; then echo "ERROR $name: no compila con la referencia"; grep -a 'error' "$W/$name/ref/bgdc.log"; fail=1; continue; fi
    # "// DCB-NEEDS: lib..." en el .prg: el .dcb de BGD2 debe listar esas dependencias (si no, la prueba no prueba nada)
    for dep in $(sed -n 's#^// DCB-NEEDS: ##p' "$prg"); do
        strings -a "$W/$name/ref/$name.dcb" | grep -qx "$dep" || { echo "FALLA $name: el .dcb de BGD2 no lista $dep"; fail=1; }
    done
    cp "$W/$name/ref/$name.dcb" "$W/$name/ref/run/"
    cp "$W/$name/ref/$name.dcb" "$W/$name/new/run/"
    (cd "$W/$name/newc" && LD_LIBRARY_PATH="$NEW" "$NEW/bgd3c" "$name.prg" "${opts[@]}" > bgdc.log 2>&1)
    [ -f "$W/$name/newc/$name.dcb3" ] && cp "$W/$name/newc/$name.dcb3" "$W/$name/newc/run/"
    input=$(sed -n 's#^// INPUT: ##p' "$prg")
    run "$REF" "$name.dcb" "$W/$name/ref/run" "$W/$name/ref.out" "$input"
    run "$NEW" "$name.dcb" "$W/$name/new/run" "$W/$name/new.out" "$input"
    run "$NEW" "$name.dcb3" "$W/$name/newc/run" "$W/$name/newc.out" "$input"
    want="$W/$name/ref.out"; [ -f "${prg%.prg}.expected" ] && want="${prg%.prg}.expected"
    lines=$(wc -l < "$want")
    last=$(tail -1 "$want")
    if ! cmp -s "$want" "$W/$name/new.out"; then
        echo "FALLA $name (mismo .dcb)"; diff "$want" "$W/$name/new.out" | head -8; fail=1
    elif ! cmp -s "$want" "$W/$name/newc.out"; then
        echo "FALLA $name (compilado con bgd3)"; diff "$want" "$W/$name/newc.out" | head -8; fail=1
    else
        echo "ok $name: $lines lineas identicas ($last)"
    fi
done
[ $fail = 0 ] && echo "REGRESION OK ($total programas)" || exit 1
