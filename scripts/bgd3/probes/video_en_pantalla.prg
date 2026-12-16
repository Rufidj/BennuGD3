// El video usado como grafico de un proceso se ve en pantalla (lee la pantalla; imprime colores para comparar backends).
// Necesita clip420.ogv (bgdcore/tests/data/video) en el directorio de ejecucion.
import "libmod_gfx";
import "libmod_misc";

process main()
private int * m; int g, s, i, px, py, n;
begin
    set_mode(64, 64);
    set_fps(30, 0);
    m = media_load("clip420.ogv", &g);
    media_play(m);
    graph = g; x = 32; y = 32;
    for (i = 0; i < 12; i++) frame; end
    s = screen_get();
    for (py = 8; py < 56; py += 2)
        for (px = 0; px < 64; px += 2)
            if ((map_get_pixel(0, s, px, py) >> 8) != 0) n++; end
        end
    end
    if (n > 500) say("OK    pixeles con color: " + n); else say("FALLA pixeles con color: " + n); end
    say("colores: " + map_get_pixel(0, s, 4, 12) + " " + map_get_pixel(0, s, 20, 12) + " " + map_get_pixel(0, s, 44, 12) + " " + map_get_pixel(0, s, 60, 12));
    media_unload(m);
end
