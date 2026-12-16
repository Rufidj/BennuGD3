// Primitivas multiples (solo con ENABLE_MULTIDRAW): lineas de 2 puntos, posicion, mover y borrar objetos.
import "libmod_gfx";
import "libmod_misc";
global
    int32 pts[3];       // dos puntos: x0,y0,x1,y1
    int32 rec[3];       // un rectangulo: x,y,w,h
    int ROJO;
end

function ok(string n, int cond)
begin
    if (cond) say("OK    " + n); else say("FALLA " + n); end
end

function int hay_rojo(int g_, int px, int py)
private int dy, n;
begin
    for (dy = -1; dy <= 1; dy++) if (map_get_pixel(0, g_, px, py + dy) == ROJO) n++; end end
    return n > 0;
end

process main()
private int m, o, s, px, py, pz;
begin
    set_mode(64, 64);
    ROJO = rgba(255, 0, 0, 255); drawing_color(ROJO);
    pts[0] = 2; pts[1] = 5; pts[2] = 20; pts[3] = 5;
    rec[0] = 3; rec[1] = 4; rec[2] = 5; rec[3] = 6;

    m = map_new(32, 16); map_clear(0, m, rgba(0, 0, 0, 255));
    drawing_map(0, m); draw_lines(2, &pts[0]); drawing_map(0, 0);
    ok("1 draw_lines con 2 puntos dibuja", hay_rojo(m, 10, 5));

    o = draw_lines(2, &pts[0]);
    draw_coords(o, &px, &py, &pz);
    ok("2 lineas: posicion = primer punto (x=" + px + " y=" + py + ")", px == 2 && py == 5);
    draw_move(o, 10, 40);
    ok("3 lineas: mover lleva el primer punto (" + pts[0] + "," + pts[1] + " - " + pts[2] + "," + pts[3] + ")",
       pts[0] == 10 && pts[1] == 40 && pts[2] == 28 && pts[3] == 40);
    frame; frame;
    s = screen_get(); ok("4 lineas: se ve en la posicion nueva", hay_rojo(s, 15, 40));
    draw_delete(o);
    say("OK    5 lineas: borrado sin caerse");

    o = draw_rectangles_filled(1, &rec[0]);
    draw_coords(o, &px, &py, &pz);
    ok("6 rectangulos: posicion = primero (x=" + px + " y=" + py + ")", px == 3 && py == 4);
    draw_move(o, 30, 30);
    ok("7 rectangulos: mover (" + rec[0] + "," + rec[1] + " " + rec[2] + "x" + rec[3] + ")",
       rec[0] == 30 && rec[1] == 30 && rec[2] == 5 && rec[3] == 6);
    draw_delete(o);
    say("OK    8 rectangulos: borrado sin caerse");
end
