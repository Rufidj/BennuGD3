// gfx (3): sobrecargas que faltaban: advance/xadvance, regiones, screen_get, set_fps, desktop_get_size, write_var de 5 argumentos,
// write_get_rgba, map_clear de 2 argumentos, map_put con 6/14/15 argumentos, map_clone, fpg_add, center_set, glyph_set,
// drawing_rgba/z globales y por objeto, draw_move, draw_point y las figuras rellenas con color, path_find. Necesita display (xvfb).
import "libmod_gfx";
import "libmod_misc";

global
    int vg = 7;

function int sum(int g)
private int px; int py; int s;
begin
    for (py = 0; py < 64; py++) for (px = 0; px < 64; px++) s = (s * 31 + map_get_pixel(0, g, px, py) + 1) % 1000000007; end end
    return s;
end

process mover(int g)
private int r; int ra; int rb;
begin
    x = 100; y = 100; graph = g; angle = 0;
    advance(10.0); say("advance " + x + "," + y);
    angle = 90000; advance(5.5); say("advance 90 " + x + "," + y);
    xadvance(180000, 20.0); say("xadvance " + x + "," + y);
    xadvance(0, 0.0); say("xadvance 0 " + x + "," + y);
    region_define(1, 90, 80, 50, 50);
    say("region_out " + region_out(id, 1) + " " + region_out(id, 0));
    x = 500; say("region_out fuera " + region_out(id, 1));
    ra = 0;
end

process main()
private
    int g; int g2; int g3; int f; int n; int txt; int rr; int gg; int bb; int aa; int o; int pa; int res; int t;
    int pointer rp; int w; int h; double dx;
begin
    set_mode(320, 240);
    g = map_new(64, 64, 32); g2 = map_new(64, 64, 32); g3 = map_new(64, 64, 32);
    map_clear(0, g, rgb(255, 0, 0)); map_clear(0, g2, rgba(0, 255, 0, 128));
    mover(g);
    frame;
    say("screen_get " + (screen_get() != 0));
    say("set_fps " + set_fps(60, 0) + " " + set_fps(30, 1));
    say("desktop " + desktop_get_size(&w, &h) + " " + (w > 0) + " " + (h > 0));

    // texto: write_var de 5 argumentos y color del texto
    txt = write_var(0, 5, 5, ALIGN_TOP_LEFT, vg);
    say("write_var " + (txt != 0));
    write_set_rgba(txt, 10, 200, 30, 255);
    say("write_get_rgba " + write_get_rgba(txt, &rr, &gg, &bb, &aa) + " " + rr + "," + gg + "," + bb + "," + aa);
    write_delete(txt);

    // mapas: borrar completo, poner con distintos numeros de argumentos, clonar
    map_clear(0, g3, rgb(1, 2, 3)); map_clear(0, g3); say("map_clear2 " + sum(g3));
    map_put(0, g3, 0, g, 10, 10); say("put6 " + sum(g3));
    map_put(0, g3, 0, g2, 20, 20, 45000, 100, 100, 0, 255, 255, 255, 255); say("put14 " + sum(g3));
    map_put(0, g3, 0, g, 30, 30, 0, 50, 50, 0, 255, 128, 64, 200, BLEND_ADD); say("put15 " + sum(g3));
    n = map_clone(0, g3); say("clone " + (n != 0) + " " + (n != g3) + " " + (sum(n) == sum(g3)));

    // fpg: crear, anadir y comprobar
    f = fpg_new();
    say("fpg_add " + fpg_add(f, 5, 0, g) + " " + fpg_add(f, 6, 0, g2) + " " + map_exists(f, 5) + " " + map_exists(f, 6) + " " + map_exists(f, 7));
    // puntos de control
    say("center_set " + center_set(0, g, 10, 12) + " " + center_set(f, 5, 3, 4));
    // glifos
    n = map_new(256, 96, 32);
    say("fuente de mapa sin pintar " + fnt_new(0, n, 0, 16, 16, 32, 127, 0));
    map_clear(0, n, rgb(30, 30, 30));
    t = fnt_new(0, n, 0, 16, 16, 32, 127, 0);
    say("fuente " + (t > 0));
    say("glyph_set " + glyph_set(t, 65, 0, g) + " " + (glyph_get(t, 65) != 0));

    // objetos de dibujo: rgba, z, movimiento y figuras rellenas con color
    drawing_map(0, g3); map_clear(0, g3, 0);
    drawing_rgba(255, 200, 100, 200); say("drawing_rgba " + sum(g3));
    drawing_z(7); say("drawing_z " + drawing_z());
    draw_point(10, 10); say("point " + sum(g3));
    draw_point(12, 12, rgb(0, 0, 255)); say("point_c " + sum(g3));
    draw_rectangle_filled(5, 5, 20, 20, rgb(10, 20, 30)); say("rectf_c " + sum(g3));
    draw_circle_filled(32, 32, 10, rgb(200, 100, 5)); say("circlef_c " + sum(g3));
    drawing_map(0, 0);
    o = draw_circle(20, 20, 5);
    say("rgba obj " + drawing_rgba(o, 1, 2, 3, 4) + " z obj " + drawing_z(o, 3));
    say("move " + draw_move(o, 33, 44));

    // path_find: camino en un mapa negro con un muro con hueco
    map_clear(0, g3, rgba(0, 0, 0, 255));
    drawing_map(0, g3); drawing_color(rgb(255, 255, 255)); draw_rectangle_filled(10, 0, 12, 40); drawing_map(0, 0);
    pa = path_new(0, g3);
    say("path_new " + (pa != 0));
    if (pa != 0)
        res = path_find(pa, 2, 2, 30, 2, 0);
        rp = res; n = 0;
        if (res != 0)
            while (*rp != -1 && n < 200) n++; rp++; end
        end
        say("path_find " + (res != 0) + " pasos " + n);
        if (res != 0) path_free_results(res); end
        res = path_find(pa, 2, 2, 30, 2, 0, 1, 0);
        say("path_find2 " + (res != 0));
        if (res != 0) path_free_results(res); end
        path_destroy(pa);
    end
    let_me_alone();
    say("fin");
end
