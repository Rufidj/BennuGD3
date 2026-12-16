import "libmod_gfx";
import "libmod_input";
import "libmod_misc";

// Many processes at once: hundreds or thousands of balls, each one a process, with rotation, shader and shapes.
// Each key or button turns one thing on or off to see how much it costs:
//   1 / X         rotate
//   2 / O         move
//   3 / SQUARE    show the balls
//   4 / TRIANGLE  show the shapes
//   5 / R1        box with shader
//   UP/DOWN       400 balls more or less.  Quit: ESC or OPTIONS.

global
    int g_bola, g_cuadro;
    int gira = 1, mueve = 1, ver_bolas = 1, ver_figuras = 1, ver_shader = 1;
    int cuantas;
    int bolas[20000];
    int textos[5];
    int antes[32];
end

process bola(double x, double y, int vx, int vy, int vel)
begin
    loop
        if (ver_bolas) graph = g_bola; else graph = 0; end
        if (mueve)
            x += vx;
            y += vy;
            if (x < 0 or x > 1280) vx = -vx; end
            if (y < 0 or y > 720) vy = -vy; end
        end
        if (gira) angle += vel; end
        frame;
    end
end

process muestra(double x, double y, double size, byte alpha)
begin
    graph = g_cuadro;
    loop
        if (gira) angle += 700; end
        frame;
    end
end

process con_shader(int sh)
begin
    shader = sh;
    x = 640; y = 560; size = 150;
    loop
        if (ver_shader) graph = g_cuadro; else graph = 0; end
        frame;
    end
end

function pon_bolas(int n)
begin
    while (cuantas < n)
        bolas[cuantas] = bola(rand(0, 1280), rand(0, 720), rand(-4, 4), rand(-4, 4), rand(-3000, 3000));
        cuantas++;
    end
    while (cuantas > n)
        cuantas--;
        signal(bolas[cuantas], s_kill);
    end
end

function figuras()
begin
    draw_delete(0);
    if (ver_figuras)
        drawing_map(0, 0);
        drawing_color(rgba(0, 255, 0, 255));
        draw_rectangle(20, 20, 300, 100);
        draw_circle(640, 360, 300);
        draw_line(0, 719, 1279, 0);
        drawing_color(rgba(255, 0, 255, 160));
        draw_rectangle_filled(960, 500, 280, 180);
        draw_circle_filled(1100, 150, 90);
    end
end

function string si(int v)
begin
    if (v) return "YES"; end
    return "NO";
end

function estado()
private
    int i;
begin
    for (i = 0; i < 5; i++)
        if (textos[i]) write_delete(textos[i]); end
    end
    textos[0] = write(0, 10, 90, 0, "1 / X  rotate: " + si(gira));
    textos[1] = write(0, 10, 105, 0, "2 / O  move: " + si(mueve));
    textos[2] = write(0, 10, 120, 0, "3 / SQUARE  balls: " + si(ver_bolas));
    textos[3] = write(0, 10, 135, 0, "4 / TRIANGLE  shapes: " + si(ver_figuras));
    textos[4] = write(0, 10, 150, 0, "5 / R1  box with shader: " + si(ver_shader));
end

// 1 only on the frame where it is pressed
function int pulsado(int b, int tecla)
private
    int ahora, r;
begin
    ahora = joy_getbutton(0, b) or key(tecla);
    r = ahora && !antes[b];
    antes[b] = ahora;
    return r;
end

process main()
private
    int sh;
    int cambio;
    string vs, fs, nl;
begin
    set_mode(1280, 720);
    set_fps(0, 0);
    g_bola = map_new(48, 48);
    drawing_map(0, g_bola);
    drawing_color(rgba(255, 200, 40, 255));
    draw_circle_filled(24, 24, 23);
    drawing_color(rgba(200, 40, 40, 255));
    draw_rectangle_filled(20, 4, 8, 20);
    g_cuadro = map_new(96, 96);
    map_clear(0, g_cuadro, rgba(60, 160, 255, 255));
    drawing_map(0, 0);

    pon_bolas(400);
    muestra(200, 360, 100, 255);
    muestra(500, 360, 200, 255);
    muestra(820, 360, 150, 128);

    nl = chr(10);
    vs = "#version 130" + nl + "attribute vec3 bgd_Vertex; attribute vec2 bgd_TexCoord; attribute vec4 bgd_Color;" + nl
       + "uniform mat4 bgd_ModelViewProjectionMatrix; varying vec2 uv; varying vec4 color;" + nl
       + "void main() { uv = bgd_TexCoord; color = bgd_Color; gl_Position = bgd_ModelViewProjectionMatrix * vec4(bgd_Vertex, 1.0); }" + nl;
    fs = "#version 130" + nl + "varying vec2 uv; varying vec4 color; uniform sampler2D texture0;" + nl
       + "void main() { gl_FragColor = (texture2D(texture0, uv) * color).bgra; }" + nl;
    sh = shader_create(vs, fs);
    con_shader(sh);

    write(0, 10, 10, 0, "fps:");
    write_var(0, 50, 10, 0, frame_info.fps);
    write(0, 10, 30, 0, "balls:");
    write_var(0, 70, 30, 0, cuantas);
    write(0, 10, 50, 0, "UP/DOWN: 400 balls more or less   ESC/OPTIONS: quit");
    figuras();
    estado();

    while (!key(_ESC) && !joy_getbutton(0, JOY_BUTTON_START) && !wm_info.exit_status)
        cambio = 0;
        if (pulsado(JOY_BUTTON_A, _1)) gira = !gira; cambio = 1; end
        if (pulsado(JOY_BUTTON_B, _2)) mueve = !mueve; cambio = 1; end
        if (pulsado(JOY_BUTTON_X, _3)) ver_bolas = !ver_bolas; cambio = 1; end
        if (pulsado(JOY_BUTTON_Y, _4)) ver_figuras = !ver_figuras; figuras(); cambio = 1; end
        if (pulsado(JOY_BUTTON_RIGHTSHOULDER, _5)) ver_shader = !ver_shader; cambio = 1; end
        if (pulsado(JOY_BUTTON_DPAD_UP, _UP) && cuantas < 20000) pon_bolas(cuantas + 400); end
        if (pulsado(JOY_BUTTON_DPAD_DOWN, _DOWN) && cuantas > 0) pon_bolas(cuantas - 400); end
        if (cambio) estado(); end
        frame;
    end
    exit();
end
