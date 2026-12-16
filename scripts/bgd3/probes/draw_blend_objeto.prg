// DRAWING_BLENDMODE personalizado en objetos de dibujo: por objeto (obj, ...) y global antes de crearlo.
// Mezcla usada: aditiva (ONE, ONE, ADD): rojo sobre azul tiene que dar magenta.
import "libmod_gfx";
import "libmod_misc";
const
    UNO = 1; SUMA = 32774;      // GL_ONE, GL_FUNC_ADD
end
global int AZUL, ROJO, VERDE, MAGENTA;

function ver(string nombre, int px, int py, int esperado)
private int s, v;
begin
    s = screen_get(); v = map_get_pixel(0, s, px, py); map_unload(0, s);
    if (v == esperado) say("OK    " + nombre); else say("FALLA " + nombre + " leido=" + v + " esperado=" + esperado); end
end

process main()
private int fondo, a, b;
begin
    set_mode(64, 64);
    AZUL = rgba(0, 0, 255, 255); ROJO = rgba(255, 0, 0, 255); VERDE = rgba(0, 255, 0, 255); MAGENTA = rgba(255, 0, 255, 255);
    drawing_z(10); drawing_color(AZUL); fondo = draw_rectangle_filled(0, 0, 64, 64);

    // 1) por objeto: solo cambia ese objeto
    drawing_z(0); drawing_color(ROJO); a = draw_rectangle_filled(0, 0, 16, 16);
    drawing_blendmode(a, UNO, UNO, UNO, UNO, SUMA, SUMA);
    drawing_color(VERDE); b = draw_rectangle_filled(32, 32, 16, 16);      // creado despues: mezcla normal
    frame; frame;
    ver("1 por objeto: el objeto usa la mezcla (magenta)", 8, 8, MAGENTA);
    ver("1 por objeto: uno creado despues sigue normal (verde)", 40, 40, VERDE);
    draw_delete(a); draw_delete(b);

    // 2) global y despues crear el objeto
    drawing_blendmode(UNO, UNO, UNO, UNO, SUMA, SUMA);
    drawing_color(ROJO); a = draw_rectangle_filled(0, 0, 16, 16);
    frame; frame;
    ver("2 global antes de crear: el objeto usa la mezcla (magenta)", 8, 8, MAGENTA);
end
