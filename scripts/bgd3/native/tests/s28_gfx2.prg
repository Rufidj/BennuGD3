// gfx (2): variantes de dos procesos (get_angle/get_dist/collision con ids), puntos reales, write_var con z, map_clear de region,
// map_block_copy (con mezcla, mezcla personalizada y variante corta), drawing_blendmode personalizado (global y por objeto),
// variantes con color de ellipse/rectangle_round/polygon/polyline y minimizar/maximizar la ventana. Necesita display (xvfb).
import "libmod_gfx";
import "libmod_misc";

global
    float pts[7] = 5.0, 5.0, 40.0, 8.0, 50.0, 50.0, 10.0, 55.0;
    float vx = 3.5;
    int vi = 42;

function int sum(int g)
private int px; int py; int s;
begin
    for (py = 0; py < 64; py++) for (px = 0; px < 64; px++) s = (s * 31 + map_get_pixel(0, g, px, py) + 1) % 1000000007; end end
    return s;
end

process pn(int px, int py, int gg)
begin
    x = px; y = py; graph = gg;
    loop frame; end
end

process main()
private
    float pointer pp; int g; int g2; int g3; int a; int b; int c; int t1; int t2; int t3; int i;
    double fx; double fy; double dx; double dy;
begin
    set_mode(320, 240);
    pp = &pts;
    g = map_new(64, 64, 32); g2 = map_new(64, 64, 32); g3 = map_new(64, 64, 32);
    map_clear(0, g, rgb(200, 30, 30)); map_clear(0, g2, rgba(10, 200, 10, 255)); map_clear(0, g3, 0);
    point_set(0, g, 1, 5, 7);

    // dos procesos: angulo, distancia, colision y puntos reales referidos a un proceso
    a = pn(50, 50, g); b = pn(70, 90, g); c = pn(200, 200, g);
    say("angle2 " + get_angle(a, b) + " " + get_angle(b, a) + " " + get_angle(a, c));
    say("dist2 " + get_dist(a, b) + " " + get_dist(b, a) + " " + get_dist(a, c));
    say("coll2 " + collision(a, b) + " " + collision(a, c) + " " + collision(a, a));
    i = get_real_point(a, 0, &dx, &dy);
    say("real_point2 " + i + " " + dx + "," + dy);
    i = get_real_point(a, 1, &dx, &dy);
    say("real_point2 p1 " + i + " " + dx + "," + dy);
    fx = 0; fy = 0;
    i = get_real_point(b, 3.0, 4.0, &fx, &fy);
    say("real_point3 " + i + " " + fx + "," + fy);
    say("real_point2 invalido " + get_real_point(99999, 0, &dx, &dy) + " coll2 invalido " + collision(99999, a) + " real3 invalido " + get_real_point(99999, 1.0, 1.0, &fx, &fy));

    // write_var con z: texto con una variable global (el texto se actualiza solo)
    t1 = write_var(0, 5, 5, 3, ALIGN_TOP_LEFT, vx);
    t2 = write_var(0, 5, 20, 3, ALIGN_TOP_LEFT, vi);
    say("write_var2 " + (t1 != 0) + " " + (t2 != 0) + " " + (t1 != t2));
    frame;
    write_delete(t1); write_delete(t2);

    // map_clear de una region (sin color: transparente)
    map_clear(0, g3, rgb(1, 2, 3)); map_clear(0, g3, 10, 10, 30, 30); say("map_clear3 " + sum(g3));
    map_clear(0, g3, 40, 5, 20, 25); say("map_clear3 invertido " + sum(g3));

    // map_block_copy: con mezcla (16), mezcla personalizada (22) y corto (10 args, mismo fichero)
    map_clear(0, g3, 0);
    map_block_copy(0, g3, 0, 0, 0, g, 0, 0, 32, 32, 0, 255, 255, 255, 255, BLEND_NORMAL); say("block3 normal " + sum(g3));
    map_block_copy(0, g3, 8, 8, 0, g2, 0, 0, 40, 40, 0, 200, 100, 50, 128, BLEND_ADD); say("block3 add " + sum(g3));
    map_block_copy(0, g3, 4, 4, 0, g2, 0, 0, 20, 20, 0, 255, 255, 255, 255, BLEND_CUSTOM, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_FUNC_ADD, GL_FUNC_ADD);
    say("block4 custom " + sum(g3));
    map_clear(0, g3, 0);
    map_block_copy(0, g3, 3, 3, g, 0, 0, 30, 30, 0); say("block5 " + sum(g3));
    map_block_copy(0, g3, 20, 20, g2, 5, 5, 30, 30, 0); say("block5 b " + sum(g3));

    // drawing_blendmode personalizado: global (6 args) y por objeto (7 args)
    map_clear(0, g, 0); drawing_map(0, g); drawing_color(rgba(255, 128, 0, 128));
    say("blend3 " + drawing_blendmode(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_FUNC_ADD, GL_FUNC_ADD));
    draw_circle_filled(32, 32, 20); say("blend3 circulo " + sum(g));
    drawing_blendmode(0);
    drawing_map(0, 0);
    a = draw_circle(16, 16, 9);
    say("blend4 " + drawing_blendmode(a, GL_ONE, GL_ONE, GL_ONE, GL_ONE, GL_FUNC_ADD, GL_FUNC_ADD) + " invalido " + drawing_blendmode(0, 1, 1, 1, 1, 1, 1));

    // variantes con color de las figuras
    map_clear(0, g, 0); drawing_map(0, g); drawing_color(rgb(255, 255, 255));
    draw_ellipse(32, 32, 20, 10, 3, rgb(255, 0, 0)); say("ellipse_c " + sum(g));
    draw_ellipse_filled(32, 32, 10, 5, 4, rgb(0, 255, 0)); say("ellipse_f_c " + sum(g));
    draw_rectangle_round(2, 2, 40, 40, 5, rgb(0, 0, 255)); say("round_c " + sum(g));
    draw_rectangle_round_filled(6, 6, 30, 30, 4, rgb(255, 255, 0)); say("round_f_c " + sum(g));
    draw_polygon(4, pp, rgb(10, 200, 200)); say("polygon_c " + sum(g));
    draw_polygon_filled(4, pp, rgb(200, 10, 200)); say("polygon_f_c " + sum(g));
    draw_polyline(4, pp, 1, rgb(100, 100, 255)); say("polyline_c " + sum(g));
    drawing_map(0, 0);

    // ventana: minimizar/maximizar/restaurar (sin gestor de ventanas puede no hacer nada, solo se comprueba que no falla)
    window_minimize(); window_restore(); window_maximize(); window_restore();
    let_me_alone();
    say("fin");
end
