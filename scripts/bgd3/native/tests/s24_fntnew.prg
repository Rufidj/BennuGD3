// Las 8 variantes de FNT_NEW desde un mapa (con/sin region, charmap y celdas), mismo resultado en bgdi y en nativo. Necesita display (xvfb).
import "libmod_gfx";
import "libmod_misc";

process main()
private
    int g; int f; int px; int py; int i;
begin
    set_mode(320, 240);
    g = map_new(256, 128, 8);
    map_clear(0, g, 15);
    for (py = 0; py < 128; py += 16)
        for (px = 0; px < 256; px += 16) map_put_pixel(0, g, px, py, 40); end
    end
    say("sin mapa=" + fnt_new(0, 9999, 0, 16, 16, 32, 127, 0));
    f = fnt_new(0, g, 0, 16, 16, 32, 127, 0);                                               say("v1 " + (f > 0) + " ancho=" + text_width(f, "AB"));
    f = fnt_new(0, g, 0, 16, 16, 32, 127, 0, "ABCDEFGHIJKLMNOPQRSTUVWXYZ");                 say("v2 " + (f > 0) + " ancho=" + text_width(f, "AB"));
    f = fnt_new(0, g, 0, 0, 128, 64, 0, 16, 16, 32, 127, 0);                                say("v3 " + (f > 0) + " ancho=" + text_width(f, "AB"));
    f = fnt_new(0, g, 0, 0, 128, 64, 0, 16, 16, 32, 127, 0, "ABCDEFGHIJKLMNOPQRSTUVWXYZ"); say("v4 " + (f > 0) + " ancho=" + text_width(f, "AB"));
    f = fnt_new(0, g, 0, 16, 16, 32, 127, 0, 16, 16, 1, 1, 2);                              say("v5 " + (f > 0) + " ancho=" + text_width(f, "AB"));
    f = fnt_new(0, g, 0, 16, 16, 32, 127, 0, "ABCDEFGHIJKLMNOPQRSTUVWXYZ", 16, 16, 1, 1, 2); say("v6 " + (f > 0) + " ancho=" + text_width(f, "AB"));
    f = fnt_new(0, g, 0, 0, 128, 64, 0, 16, 16, 32, 127, 0, 16, 16, 1, 1, 2);              say("v7 " + (f > 0) + " ancho=" + text_width(f, "AB"));
    f = fnt_new(0, g, 0, 0, 128, 64, 0, 16, 16, 32, 127, 0, "ABCDEFGHIJKLMNOPQRSTUVWXYZ", 16, 16, 1, 1, 2); say("v8 " + (f > 0) + " ancho=" + text_width(f, "AB"));
    for (i = 0; i < 2000; i++) f = fnt_new(0, g, 0, 16, 16, 32, 127, 0, "ABC"); fnt_unload(f); end
    say("fin");
end
