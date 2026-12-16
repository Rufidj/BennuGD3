// Coherencia de un mapa entre RAM (surface) y textura: put/get_pixel mezclados con draw, clear, blit, clone y save.
// Cada caso usa un mapa nuevo. "(get previo)" = hubo una lectura antes, asi que ya existe la copia en RAM.
import "libmod_gfx";
import "libmod_misc";
global int R, G, B, T, A;

function int mapa(int color) begin return map_new(16, 16); end
function ver(string nombre, int g_, int px, int py, int esperado)
private int v;
begin
    v = map_get_pixel(0, g_, px, py);
    if (v == esperado) say("OK    " + nombre); else say("FALLA " + nombre + " leido=" + v + " esperado=" + esperado); end
end
function rect(int g_, int px, int py, int pw, int ph, int color)
begin
    drawing_map(0, g_); drawing_color(color); draw_rectangle_filled(px, py, pw, ph); drawing_map(0, 0);
end

process main()
private int m, c, d, v;
begin
    set_mode(64, 64);
    R = rgba(255, 0, 0, 255); G = rgba(0, 255, 0, 255); B = rgba(0, 0, 255, 255);
    T = rgba(10, 200, 30, 128); A = rgba(200, 100, 50, 128);

    m = mapa(0); map_put_pixel(0, m, 1, 1, R); ver("01 nuevo+put", m, 1, 1, R);

    m = mapa(0); map_clear(0, m, B); v = map_get_pixel(0, m, 1, 1); map_put_pixel(0, m, 1, 1, R);
    ver("02 get,put (el pixel)", m, 1, 1, R); ver("02 get,put (el resto)", m, 5, 5, B);

    m = mapa(0); map_clear(0, m, B); rect(m, 0, 0, 8, 8, G); map_put_pixel(0, m, 12, 12, R);
    ver("03 draw,put (lo dibujado)", m, 1, 1, G); ver("03 draw,put (el put)", m, 12, 12, R);

    m = mapa(0); map_clear(0, m, B); map_put_pixel(0, m, 12, 12, R); rect(m, 0, 0, 8, 8, G);
    ver("04 put,draw (lo dibujado)", m, 1, 1, G); ver("04 put,draw (el put)", m, 12, 12, R);

    c = mapa(0); map_clear(0, c, B); map_put_pixel(0, c, 1, 1, R); d = mapa(0); map_clear(0, d, G);
    map_put(0, d, 0, c, 8, 8); ver("05 put,usar como origen", d, 1, 1, R);

    m = mapa(0); map_clear(0, m, B); v = map_get_pixel(0, m, 1, 1); map_clear(0, m, G); ver("06 clear (get previo)", m, 1, 1, G);

    m = mapa(0); map_put_pixel(0, m, 1, 1, R); map_clear(0, m, B); ver("07 put,clear entero", m, 1, 1, B);

    m = mapa(0); map_clear(0, m, B); map_put_pixel(0, m, 12, 12, R); map_clear(0, m, 0, 0, 7, 7, G);
    ver("08 put,clear region (el put)", m, 12, 12, R); ver("08 put,clear region (la region)", m, 1, 1, G);

    m = mapa(0); map_clear(0, m, B); map_put_pixel(0, m, 12, 12, R); c = map_new(4, 4); map_clear(0, c, G);
    map_put(0, m, 0, c, 2, 2); ver("09 put,blit encima (el put)", m, 12, 12, R); ver("09 put,blit encima (el blit)", m, 1, 1, G);

    m = mapa(0); map_put_pixel(0, m, 1, 1, R); c = map_clone(0, m); ver("10 put,clone", c, 1, 1, R);

    m = mapa(0); map_clear(0, m, B); v = map_get_pixel(0, m, 1, 1); rect(m, 0, 0, 8, 8, G); c = map_clone(0, m);
    ver("11 draw,clone (get previo)", c, 1, 1, G);

    m = mapa(0); map_clear(0, m, B); v = map_get_pixel(0, m, 1, 1); rect(m, 0, 0, 8, 8, G); ver("19 get,draw,get", m, 1, 1, G);

    m = mapa(0); map_clear(0, m, B); rect(m, 0, 0, 8, 8, G); c = map_clone(0, m);
    ver("12 draw,clone", c, 1, 1, G); ver("12 draw,clone (el resto)", c, 12, 12, B);

    m = mapa(0); map_clear(0, m, T); c = map_clone(0, m); ver("13 clone con alfa", c, 3, 3, T);

    m = mapa(0); map_clear(0, m, B); map_put_pixel(0, m, 1, 1, R); map_save(0, m, "m.png"); c = map_load("m.png");
    ver("14 put,save,load", c, 1, 1, R);

    m = mapa(0); map_clear(0, m, A); d = mapa(0); map_clear(0, d, B); map_put(0, d, 0, m, 8, 8); rect(m, 0, 0, 4, 4, G);
    ver("15 bajar semitransparente tras usarlo de origen", m, 12, 12, A);

    c = mapa(0); map_clear(0, c, B); d = mapa(0); map_put(0, d, 0, c, 8, 8); map_put_pixel(0, c, 1, 1, R);
    m = mapa(0); map_put(0, m, 0, c, 8, 8); ver("16 origen,put,origen", m, 1, 1, R);

    m = map_new(13, 7); map_clear(0, m, B); rect(m, 0, 0, 3, 2, G); rect(m, 11, 5, 2, 2, R); c = map_clone(0, m);
    ver("17 clone 13x7 arriba-izq", c, 0, 0, G); ver("17 clone 13x7 abajo-der", c, 12, 6, R); ver("17 clone 13x7 centro", c, 6, 3, B);

    m = mapa(0); map_clear(0, m, B); c = map_clone(0, m); rect(c, 0, 0, 8, 8, G);
    ver("18 clone independiente (original)", m, 1, 1, B); ver("18 clone independiente (clon)", c, 1, 1, G);
end
