/* Mundo bgdcore: los mismos adaptadores sobre bgc_gfx_drawing_*. */
#include <stdint.h>
#include <bgdcore/sdl_interop.h>
#include "drworld.h"

#define D(h) ((bgc_drawing *)(intptr_t)(h))

int64_t new_dr_new(int kind, const int64_t *p, int64_t z) {
    bgc_drawing *d = NULL;
    bgc_gfx_drawing_z = z;
    switch (kind) {
        case 0: d = bgc_gfx_drawing_point(p[0], p[1]); break;
        case 1: d = bgc_gfx_drawing_line(p[0], p[1], p[2], p[3]); break;
        case 2: d = bgc_gfx_drawing_rectangle(p[0], p[1], p[2], p[3]); break;
        case 3: d = bgc_gfx_drawing_rectangle_filled(p[0], p[1], p[2], p[3]); break;
        case 4: d = bgc_gfx_drawing_circle(p[0], p[1], p[2]); break;
        case 5: d = bgc_gfx_drawing_circle_filled(p[0], p[1], p[2]); break;
        case 6: d = bgc_gfx_drawing_bezier(p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8]); break;
        case 7:  d = bgc_gfx_drawing_points(p[0], (bgc_point *)(intptr_t)p[1]); break;
        case 8:  d = bgc_gfx_drawing_lines(p[0], (bgc_point *)(intptr_t)p[1]); break;
        case 9:  d = bgc_gfx_drawing_rectangles(p[0], (bgc_irect *)(intptr_t)p[1]); break;
        case 10: d = bgc_gfx_drawing_rectangles_filled(p[0], (bgc_irect *)(intptr_t)p[1]); break;
    }
    return (int64_t)(intptr_t)d;
}
void new_dr_move(int64_t h, int64_t x, int64_t y) { bgc_gfx_drawing_move(D(h), x, y); }
void new_dr_delete(int64_t h) { if (h) bgc_gfx_drawing_destroy(D(h)); else bgc_gfx_drawing_destroy_all(); }
void new_dr_color(int64_t h, int r, int g, int b, int a) { bgc_gfx_drawing_set_color(D(h), (uint8_t)r, (uint8_t)g, (uint8_t)b, (uint8_t)a); }
void new_dr_position(int64_t h, int64_t *x, int64_t *y) { bgc_gfx_drawing_get_position(D(h), x, y, NULL); }
void new_dr_blend(int64_t h, int64_t mode) { bgc_gfx_drawing_set_blend_mode(D(h), mode); }
void new_dr_z(int64_t h, int64_t z) { bgc_gfx_drawing_set_z(D(h), z); }

void new_map_blockcopy(const int64_t *p) {
    bgc_gfx_map_block_copy(p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8], p[9], p[10],
                           (uint8_t)p[11], (uint8_t)p[12], (uint8_t)p[13], (uint8_t)p[14], p[15], NULL);
}
void new_map_mapput(const int64_t *p) { bgc_gfx_map_put(bgc_gfx_bitmap_get(p[0], p[1]), bgc_gfx_bitmap_get(p[2], p[3]), p[4], p[5]); }
int64_t new_map_loadimg(const char *path) { return bgc_gfx_load_image(path); }

#include <stdio.h>
#include <string.h>

/* Solo bgdcore: map_save + load_image, bgc_load_async y validaciones de paleta. Devuelve el numero de fallos. */
static int64_t slow_len(const char *path) { SDL_Delay(30); return (int64_t)strlen(path); }

int check_new_map(void) {
    int fails = 0;
#define EXPECT(c, msg) do { if (!(c)) { printf("FAIL %s\n", msg); fails++; } } while (0)
    bgc_graph *g = bgc_gfx_bitmap_new_syslib(17, 9);
    bgc_gfx_clear_as(g, (int)0xff102030);
    for (int i = 0; i < 9; i++) { bgc_gfx_drawing_color_r = (uint8_t)(20 * i); bgc_gfx_drawing_color_g = 200; bgc_gfx_drawing_color_b = 40; bgc_gfx_drawing_color_a = 255;
        bgc_gfx_drawing_blend_mode = BGC_BLEND_DISABLED; bgc_gfx_draw_point(g, NULL, i, i); }
    EXPECT(bgc_gfx_map_save(g, "saved.png") == 0, "map_save con SDL_Renderer debe devolver 0 (IMG_SavePNG)");
    int64_t code = bgc_gfx_load_image("saved.png");
    bgc_graph *l = code ? bgc_gfx_bitmap_get(0, code) : NULL;
    EXPECT(l && l->width == 17 && l->height == 9, "recargar el PNG guardado");
    int diff = 0;
    for (int y = 0; l && y < 9; y++) for (int x = 0; x < 17; x++) diff += bgc_gfx_get_pixel(g, x, y) != bgc_gfx_get_pixel(l, x, y);
    EXPECT(!diff, "el PNG recargado tiene otros pixeles");
    EXPECT(bgc_gfx_load_image("no_existe.png") == 0, "imagen inexistente");
    EXPECT(bgc_gfx_map_save(NULL, "x.png") == -1, "map_save sin grafico");
    bgc_color c[4];
    EXPECT(bgc_gfx_map_get_palette(g, 0, 4, c) < 0, "paleta de un grafico de 32 bits");
    EXPECT(bgc_gfx_map_set_palette(NULL, 0, 4, c) == -1, "paleta de NULL");
    EXPECT(bgc_gfx_map_get_palette(g, 200, 100, c) == -1, "paleta fuera de rango");
    remove("saved.png");
    if (l) bgc_gfx_grlib_unload_map(0, code);
    bgc_gfx_grlib_unload_map(0, g->code);

    int64_t r1 = 0, r2 = 0;
    EXPECT(bgc_load_async(slow_len, "abc", &r1) == 0 && bgc_load_async(slow_len, "abcdef", &r2) == 0, "lanzar cargas");
    EXPECT(r1 == BGC_LOAD_WAITING || r1 == 3, "estado de espera");
    for (int i = 0; i < 200 && (*(volatile int64_t *)&r1 == BGC_LOAD_WAITING || *(volatile int64_t *)&r2 == BGC_LOAD_WAITING); i++) SDL_Delay(10);
    EXPECT(r1 == 3 && r2 == 6, "resultado de la carga asincrona");
    int64_t r3 = 0;
    EXPECT(bgc_load_async(NULL, "x", &r3) == -1 && r3 == -1, "carga sin funcion");
    if (!fails) printf("ok   map_save/load_image, bgc_load_async y paletas\n");
    return fails;
}

/* Video (solo bgdcore, con SDL_Renderer): se decodifica y se ve en el grafico; los errores respetan el timeout. */
int check_video(const char *dir) {
#ifdef BGC_WITH_VIDEO
    int fails = 0;
    char path[1024];
    int64_t graph = 0;
    snprintf(path, sizeof path, "%s/clip420.ogv", dir);
    bgc_media *m = bgc_gfx_media_load(path, &graph, 3000);
    if (!m || !graph) { printf("FAIL video: no carga %s\n", path); return 1; }
    if (bgc_gfx_media_play(m) != 0) { printf("FAIL video: play\n"); fails++; }
    Uint32 t0 = SDL_GetTicks();
    while (bgc_gfx_media_get_status(m) == BGC_MEDIA_STATUS_PLAYING && SDL_GetTicks() - t0 < 5000) { bgc_gfx_update_objects(); SDL_Delay(5); }
    if (bgc_gfx_media_get_status(m) != BGC_MEDIA_STATUS_ENDED) { printf("FAIL video: estado final %d\n", bgc_gfx_media_get_status(m)); fails++; }
    bgc_graph *g = bgc_gfx_bitmap_get(0, graph);
    int distinct = 0; int64_t last = -2;
    for (int x = 0; g && x < 64; x += 4) { int64_t c = bgc_gfx_get_pixel(g, x, 10); if (c != last) distinct++; last = c; }
    if (!g || g->width != 64 || g->height != 48 || distinct < 3) { printf("FAIL video: el fotograma no llega al grafico (%d colores)\n", distinct); fails++; }
    bgc_gfx_media_unload(m);

    static const char *BAD[] = { "clip444.ogv", "README", "no_existe.ogv" };
    for (int i = 0; i < 3; i++) {
        snprintf(path, sizeof path, "%s/%s", dir, BAD[i]);
        t0 = SDL_GetTicks();
        bgc_media *b = bgc_gfx_media_load(path, &graph, 600);
        Uint32 dt = SDL_GetTicks() - t0;
        if (b || dt > 3000) { printf("FAIL video: %s debia fallar a tiempo (ret=%p, %u ms)\n", BAD[i], (void *)b, dt); fails++; }
        if (b) bgc_gfx_media_unload(b);
    }
    if (!fails) printf("ok   video: decodificado y visible; 4:4:4, no-video e inexistente fallan sin colgarse\n");
    return fails;
#else
    (void)dir; printf("(sin video: BGC_WITH_VIDEO desactivado)\n"); return 0;
#endif
}
