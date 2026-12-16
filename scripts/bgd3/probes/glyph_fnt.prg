// GLYPH_GET / GLYPH_SET: en un .fnt clona/sustituye el grafico de la letra; en un atlas (fuente 0) get devuelve el recorte y set no hace nada.
import "libmod_gfx";
import "libmod_misc";
process main()
private int f, g, m;
begin
    set_mode(64, 64);
    f = fnt_load("columns.fnt");
    g = glyph_get(f, 48);
    say("fnt: glyph_get clona = " + (g > 0) + ", ancho " + map_info(0, g, G_WIDTH));
    m = map_new(8, 8); glyph_set(f, 48, 0, m);
    g = glyph_get(f, 48);
    say("fnt: tras glyph_set, ancho " + map_info(0, g, G_WIDTH));
    say("atlas: glyph_get = " + glyph_get(0, 65));
    glyph_set(0, 65, 0, m);
    say("atlas: glyph_set no se cae");
end
