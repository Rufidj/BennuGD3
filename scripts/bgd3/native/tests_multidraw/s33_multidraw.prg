// primitivas multiples de dibujo (solo con BGDCORE_MULTIDRAW=ON): draw_points, draw_lines, draw_rectangles y draw_rectangles_filled,
// con el color global, con color propio (3.er parametro) y como objetos de dibujo. Mismo resultado en bgdi y nativo.
// Se ejecuta con: BGD_BUILD=<build con MULTIDRAW> scripts/bgd3/native/compare.sh <tmp> scripts/bgd3/native/tests_multidraw/*.prg
import "libmod_gfx";
import "libmod_misc";

global
    int32 pts[9] = 3, 3, 10, 5, 20, 20, 40, 8, 50, 50;           // 5 puntos (x, y)
    int32 lin[9] = 2, 60, 30, 40, 55, 10, 5, 5, 60, 60;          // 5 puntos unidos por segmentos
    int32 rec[11] = 2, 2, 20, 10, 25, 25, 30, 30, 5, 40, 20, 12;  // 3 rectangulos (x, y, ancho, alto)

function int sum(int g)
private int px; int py; int s;
begin
    for (py = 0; py < 64; py++) for (px = 0; px < 64; px++) s = (s * 31 + map_get_pixel(0, g, px, py) + 1) % 1000000007; end end
    return s;
end

process main()
private int g; int a; int32 pointer pp; int32 pointer pl; int32 pointer pr;
begin
    set_mode(320, 240);
    g = map_new(64, 64, 32); map_clear(0, g, 0);
    drawing_map(0, g);
    pp = &pts; pl = &lin; pr = &rec;

    drawing_color(rgb(255, 0, 0));
    say("points " + draw_points(5, pp)); say(sum(g));
    drawing_color(rgb(0, 255, 0));
    say("lines " + draw_lines(5, pl)); say(sum(g));
    drawing_color(rgb(0, 0, 255));
    say("rectangles " + draw_rectangles(3, pr)); say(sum(g));
    map_clear(0, g, 0);
    say("rectangles_filled " + draw_rectangles_filled(3, pr)); say(sum(g));

    // con color propio: no cambia el color global
    map_clear(0, g, 0);
    say("points_c " + draw_points(5, pp, rgb(255, 255, 0))); say(sum(g));
    say("lines_c " + draw_lines(5, pl, rgb(0, 255, 255))); say(sum(g));
    say("rectangles_c " + draw_rectangles(3, pr, rgb(255, 0, 255))); say(sum(g));
    say("rectangles_filled_c " + draw_rectangles_filled(3, pr, rgb(128, 128, 128))); say(sum(g));
    drawing_map(0, 0);

    // como objetos de dibujo (sin mapa de destino): devuelven un id y se pueden consultar/borrar
    a = draw_points(5, pp); say("obj points " + (a != 0));
    say("obj lines " + (draw_lines(5, pl) != 0) + " rect " + (draw_rectangles(3, pr) != 0) + " rectf " + (draw_rectangles_filled(3, pr) != 0));
    say("obj color " + drawing_color(a, rgb(1, 2, 3)));
    frame; frame;
    say("obj borrado " + draw_delete(a));
    let_me_alone();
    say("fin");
end
