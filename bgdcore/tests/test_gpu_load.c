/* SDL_gpu: carga diferida de texturas (la copia en RAM se libera al crear la textura) */
#include <stdio.h>
#include <string.h>
#include <SDL.h>
#include <bgdcore/bgdcore.h>
#include <bgdcore/gfx.h>
#include <bgdcore/sdl_interop.h>

static int fallos = 0;
#define CHECK(c, que) do { if (!(c)) { printf("FALLO %s\n", que); fallos++; } } while (0)


int main(void) {
    bgc_config cfg;
    memset(&cfg, 0, sizeof cfg);
    cfg.struct_size = sizeof cfg;
    cfg.flags = BGC_INIT_GFX;
    if (bgc_init(&cfg) || bgc_gfx_set_mode(64, 64, 0) < 0) { puts("FALLO sin video"); return 1; }
    printf("renderer: %s\n", bgc_gfx_get_renderer());

    SDL_Surface * s = SDL_CreateRGBSurfaceWithFormat(0, 64, 64, 32, SDL_PIXELFORMAT_ARGB8888);
    SDL_FillRect(s, NULL, 0xffff0000u);
    bgc_graph * g = bgc_gfx_bitmap_new(0, 0, 0, s);
    SDL_FreeSurface(s);
    CHECK(g != NULL, "crear");
    if (!g) return 1;
    CHECK(g->surface && !g->tex, "al cargar queda solo en RAM");
    bgc_gfx_texture_sync(g);
    CHECK(g->tex && !g->surface, "al crear la textura se libera la copia en RAM");

    bgc_gfx_bitmap_destroy(g);

    bgc_quit(0);
    printf("%d fallos\n", fallos);
    return fallos ? 1 : 0;
}
