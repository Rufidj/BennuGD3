// Que pixeles cubre la misma linea horizontal dibujada sobre un mapa y como objeto en pantalla, en los dos sentidos.
import "libmod_gfx";
import "libmod_misc";
global int ROJO;
function extremos(string nombre, int g_, int py)
private int px, dy, a, b;
begin
    a = -1; b = -1;
    for (px = 0; px < 40; px++)
        for (dy = -1; dy <= 1; dy++)
            if (map_get_pixel(0, g_, px, py + dy) == ROJO) if (a < 0) a = px; end b = px; end
        end
    end
    say("linea " + nombre + ": cubre de x=" + a + " a x=" + b);
end
process main()
private int m, s;
begin
    set_mode(64, 64);
    ROJO = rgba(255, 0, 0, 255); drawing_color(ROJO);
    m = map_new(40, 40); map_clear(0, m, rgba(0, 0, 0, 255));
    drawing_map(0, m); draw_line(2, 5, 20, 5); draw_line(20, 15, 2, 15); drawing_map(0, 0);
    extremos("de 2 a 20, mapa  ", m, 5);
    extremos("de 20 a 2, mapa  ", m, 15);
    draw_line(2, 40, 20, 40); draw_line(20, 50, 2, 50);
    frame; frame;
    s = screen_get();
    extremos("de 2 a 20, objeto", s, 40);
    extremos("de 20 a 2, objeto", s, 50);
end
