// MEDIA_LOAD de "x.ogv" (el que se copie al directorio) con un timeout de 2 segundos: tiene que volver.
import "libmod_gfx";
import "libmod_misc";
process main()
private int * m; int g;
begin
    set_mode(64, 64);
    m = media_load("x.ogv", &g, 2000);
    if (m == NULL) say("VUELVE devuelve NULL"); else say("VUELVE video cargado"); media_unload(m); end
end
