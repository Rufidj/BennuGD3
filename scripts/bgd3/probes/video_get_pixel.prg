// map_get_pixel sobre el grafico de un video: la segunda lectura tiene que ver un fotograma posterior.
// Necesita clip420.ogv (bgdcore/tests/data/video) en el directorio de ejecucion.
import "libmod_gfx";
import "libmod_misc";

function int suma(int g_)
private int px, py, s;
begin
    for (py = 0; py < 48; py += 2)
        for (px = 0; px < 64; px += 2) s = s * 31 + map_get_pixel(0, g_, px, py); end
    end
    return s;
end

process main()
private int * m; int g, i, a, b;
begin
    set_mode(64, 64);
    set_fps(30, 0);
    m = media_load("clip420.ogv", &g);
    if (m == NULL) say("no carga"); exit(); end
    media_play(m);
    for (i = 0; i < 5; i++) frame; end
    a = suma(g);
    for (i = 0; i < 15; i++) frame; end
    b = suma(g);
    if (a != b) say("OK    el grafico cambia entre lecturas"); else say("FALLA la segunda lectura es igual a la primera"); end
    media_unload(m);
end
