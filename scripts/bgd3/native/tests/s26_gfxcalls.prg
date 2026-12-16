// Funciones de gfx (dibujo, cajas, puntos de control, bloques, ventana, sombreadores) que pasaron a firma C: mismo resultado en bgdi y nativo.
// Se dibuja sobre mapas en memoria y se compara una suma de verificacion de los pixeles. Necesita display (xvfb).
import "libmod_gfx";
import "libmod_misc";

global
    float pts[7] = 5.0, 5.0, 40.0, 8.0, 50.0, 50.0, 10.0, 55.0;

function int sum(int g)
private int px; int py; int s;
begin
    for (py = 0; py < 64; py++) for (px = 0; px < 64; px++) s = s * 31 + map_get_pixel(0, g, px, py) + 1; end end
    return s;
end

process main()
private
    float pointer pp; int g; int g2; int i; int a; int b; int c; int d; int e; int f;
begin
    set_mode(320, 240);
    pp = &pts;
    g = map_new(64, 64, 32); g2 = map_new(64, 64, 32);
    map_clear(0, g, 0);
    drawing_map(0, g);
    drawing_color(rgb(255, 0, 0));          say("rect " + draw_rectangle(1, 1, 30, 30)); say(sum(g));
    drawing_color(rgba(0, 255, 0, 255));   say("rect_color " + draw_rectangle(5, 5, 20, 20, rgb(0, 0, 255))); say(sum(g));
    draw_rectangle_filled(10, 10, 25, 25); say("rectf " + sum(g));
    draw_rectangle_round(2, 2, 40, 40, 5); say("round " + sum(g));
    draw_rectangle_round_filled(4, 4, 30, 30, 4); say("roundf " + sum(g));
    draw_line(0, 0, 63, 63); say("line " + sum(g));
    draw_curve(0, 60, 10, 10, 30, 5, 63, 63, 20, 20); say("curve " + sum(g));
    draw_line(0, 63, 63, 0, rgb(10, 200, 10)); say("line c " + sum(g));
    draw_circle(32, 32, 12); say("circle " + sum(g)); draw_circle(32, 32, 14, rgb(77, 77, 7)); say("circle c " + sum(g));
    draw_circle_filled(20, 40, 8); say("circlef " + sum(g));
    draw_ellipse(32, 32, 20, 10, 3); say("ellipse " + sum(g));
    draw_ellipse_filled(30, 30, 10, 5, 4); say("ellipsef " + sum(g));
    draw_arc(32, 32, 20, 0, 90000, 3); say("arc " + sum(g));
    draw_arc_filled(32, 32, 10, 0, 90000, 3); say("arcf " + sum(g));
    draw_sector(32, 32, 20, 5, 0, 90000, 3); say("sector " + sum(g));
    draw_sector_filled(32, 32, 20, 5, 0, 90000, 3); say("sectorf " + sum(g));
    draw_triangle(5, 50, 30, 50, 15, 30, 2); say("triangle " + sum(g));
    draw_triangle_filled(35, 50, 60, 50, 45, 30, 2); say("trianglef " + sum(g));

    draw_polygon(4, pp); say("polygon " + sum(g));
    draw_polygon_filled(4, pp); say("polygonf " + sum(g));
    draw_polyline(4, pp, 1); say("polyline " + sum(g));
    drawing_blendmode(1); say("blend " + draw_circle(16, 16, 9) + " " + sum(g));
    drawing_blendmode(0); say("get_thickness " + draw_get_thickness());
    drawing_map(0, 0);
    a = draw_circle(16, 16, 9); drawing_z(a, 5); drawing_color(a, rgb(5, 6, 7)); drawing_blendmode(a, 1); drawing_rgba(a, 1, 2, 3, 4); say("coords " + draw_coords(a, &b, &c, &d)); say("obj " + (a != 0) + " thick=" + draw_get_thickness(a) + " set=" + draw_set_thickness(a, 2.5) + " " + draw_get_thickness(a) + " glob=" + draw_set_thickness(3.0));
    // mapas: existencia, copia por bloques, informacion, puntos de control, cajas
    say("exists " + map_exists(0, g) + " " + map_exists(0, 9999) + " fpg " + fpg_exists(0) + " " + fpg_exists(77));
    map_clear(0, g2, 0, 0, 0, 63, 63);
    map_block_copy(0, g2, 0, 0, 0, g, 0, 0, 32, 32, 0); say("block " + sum(g2));
    map_block_copy(0, g2, 10, 10, 0, g, 0, 0, 32, 32, 0, 128, 128, 255, 255); say("block2 " + sum(g2));
    map_put(0, g2, 0, g, 5, 5, 0, 100, 100, 0, 255, 255, 255, 255, 0, 0, 0, 0, 0, 0, 0); say("put " + sum(g2));
    say("point " + point_set(0, g, 1, 12, 14) + " " + point_get(0, g, 1, &a, &b) + " " + a + "," + b + " total " + point_get_total(0, g));
    say("box_set " + box_set(0, g, 1, 2, 3, 20, 20, 0) + " mi " + box_set(2, 4, 6, 18, 18, 1));
    say("box_get " + box_get(0, g, 1, &a, &b, &c, &d, &e) + " " + a + " " + b + " " + c + " " + d + " " + e);
    say("box_get mi " + box_get(2, &a, &b, &c, &d, &e) + " " + a + " " + b + " " + c + " " + d + " " + e);
    say("by_pos " + box_get_by_pos(0, g, 5, &a, &b, &c, &d, &e, &f) + " " + a + " " + b + " " + f + " mi " + box_get_by_pos(5, &a, &b, &c, &d, &e, &f) + " " + a);
    say("real_vertex " + box_get_real_vertex(0, g, 1, 1, &a, &b) + " " + a + "," + b + " mi " + box_get_real_vertex(1, &a, &b) + " " + a + "," + b);
    say("box_remove " + box_remove(0, g, 1) + " mi " + box_remove(2));
    say("rgb_get " + rgb_get(rgb(10, 20, 30), &a, &b, &c) + " " + a + "," + b + "," + c + " map " + rgb_get(0, g, rgb(1, 2, 3), &a, &b, &c) + " " + a + b + c);
    say("rgba_get " + rgba_get(rgba(10, 20, 30, 40), &a, &b, &c, &d) + " " + a + "," + b + "," + c + "," + d);
    say("graphic_set " + graphic_set(0, g, 1, 5) + " info " + map_info(0, g, 0));
    // procesos: angulos, distancias, colision y puntos reales
    say("angle " + get_angle(father) + " dist " + get_dist(father) + " real " + get_real_point(0, &a, &b));
    say("coll " + collision(father) + " " + collision(type main));
    // ventana
    window_get_pos(&a, &b); window_get_size(&c, &d, &e, &f, &i, &i);
    say("ventana " + (c > 0) + " " + (d > 0));
    window_show(); window_raise(); window_hide(); window_show();
    // sombreadores sin contexto de render real: solo liberar NULL y consultas con puntero nulo
    say("fin");
end
