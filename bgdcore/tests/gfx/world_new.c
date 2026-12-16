/* Mundo "bgdcore": la misma escena sobre libbgdcore (backend SDL_Renderer, software). */
#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <SDL.h>
#include <bgdcore/sdl_interop.h>
#include "world.h"
#include "colworld.h"
#include "drworld.h"
#include "orig_names_map.h"        /* DESPUES de todas las cabeceras del sistema y de SDL */
#define gr_load_fpg bgc_gfx_load_fpg
#define gr_load_map bgc_gfx_load_map
#define gr_font_load bgc_gfx_font_load_file

int new_world_init(void) {
    bgc_config cfg; memset(&cfg, 0, sizeof cfg); cfg.struct_size = sizeof cfg; cfg.flags = BGC_INIT_GFX;
    bgc_gfx_set_software(1);
    if (bgc_init(&cfg) != 0) { printf("bgc_init: %s\n", bgc_last_error()); return -1; }
    if (bgc_gfx_set_mode(SCN_W, SCN_H, 0) < 0) return -1;
    return 0;
}

#include "scene.inc"
int new_world_run(int n, uint32_t *out) { return scene_run(n, out); }
void new_world_exit(void) { bgc_shutdown(); }

#include "loaders.inc"
int new_loader_digest(int kind, const char *path, uint64_t *h, int *nobjs, int *npix) { return loader_digest(kind, path, h, nobjs, npix); }

/* ---- colision ---- */
static int new_index_of(int64_t id) { for (int i = 0; i < 64; i++) if (new_instance_id(i) == id) return i; return -1; }
#define W_BEGIN(n)       new_col_begin(n)
#define W_SETI(i, n, v)  new_col_set_i(i, n, v)
#define W_SETD(i, n, v)  new_col_set_d(i, n, v)
#define W_END()          new_col_end()
#define W_CALL(my, id, res) new_col_call(my, id, res)
#define W_INDEX(r)       new_index_of(r)
#define W_ID(i)          new_instance_id(i)
#define W_MOUSE(x, y)    new_col_mouse(x, y)
#define W_M(op) new_m_##op
#define W_GLYPH(op) new_glyph_##op
#include "col_scene.inc"
void new_col_scenario(unsigned seed, char *out, size_t cap) { make_graphs(); col_scenario(seed, out, cap); new_col_free(); }

/* ---- objetos de dibujo ---- */
#define W_DR(op) new_dr_##op
#define W_MAP(op) new_map_##op
#include "draw_scene.inc"
void new_drawobj_scene(unsigned seed, uint32_t *out) { drawobj_scene(seed, out); }
void new_drawobj_still(int kind, int count, int *data, int x, int y, uint32_t *out) {
    int64_t p[2] = { count, (int64_t)(intptr_t)data };
    set_color(255, 255, 255, 255, BLEND_DISABLED);
    int64_t h = new_dr_new(kind, p, 0);
    if (x >= 0) { drawobj_frame(out); new_dr_move(h, x, y); }
    drawobj_frame(out);
    new_dr_delete(h);
}
void new_math_scenario(unsigned seed, char *out, size_t cap) { make_graphs(); math_scenario(seed, out, cap); new_col_free(); }
void new_blockcopy_scene(unsigned seed, uint32_t *out) { blockcopy_scene(seed, out); }
int new_loadimg_digest(const char *path, uint64_t *h, int *npix) { return loadimg_digest(path, h, npix); }
void new_region_scenario(unsigned seed, char *out, size_t cap) { make_graphs(); region_scenario(seed, out, cap); new_col_free(); }
void new_glyph_scenario(const char *fnt, char *out, size_t cap) { glyph_scenario(fnt, out, cap); }

static void scrollmouse_scenario(unsigned seed, char *out, size_t cap);
/* ---- frames completos ---- */
static void new_background(int64_t graph) {
    bgc_gfx_state_reset();
    bgc_gfx_state.background.graph = graph;
}
static void new_scroll_setup(int n, int camera, int ratio, int x0, int y0, int z, int follows_unused) {
    bgc_scroll_extra_data *d = &bgc_gfx_state.scroll_extra[n];
    memset(d, 0, sizeof *d);
    d->camera = camera; d->ratio = ratio; d->x0 = x0; d->y0 = y0; d->x1 = x0 / 2; d->y1 = y0 / 2; d->z = z; d->follows = -1;
    d->region1 = d->region2 = 0; d->alpha = d->color_r = d->color_g = d->color_b = 255;
    d->alpha2 = d->color_r2 = d->color_g2 = d->color_b2 = 255; d->blend_mode1 = d->blend_mode2 = BLEND_DISABLED;
    (void)follows_unused;
}
static void new_scroll_move(int n, int x0, int y0) { bgc_scroll_extra_data *d = &bgc_gfx_state.scroll_extra[n]; d->x0 = x0; d->y0 = y0; d->x1 = y0; d->y1 = x0; }
#undef W_BEGIN
#undef W_SETI
#undef W_SETD
#undef W_END
#undef W_ID
#define W_BEGIN(n)       new_col_begin(n)
#define W_SETI(i, n, v)  new_col_set_i(i, n, v)
#define W_SETD(i, n, v)  new_col_set_d(i, n, v)
#define W_END()          new_col_end()                   /* crea los objetos y registra su render */
#define W_ID(i)          new_instance_id(i)
#define W_BACKGROUND(g)  new_background(g)
#define W_REGISTER(n)    (void)0
#define W_UNREGISTER(n)  new_col_free()
#define W_SCROLL_SETUP(n, tile, tile2, camera, ratio, x0, y0, z, f) new_scroll_setup(n, camera, ratio, x0, y0, z, f)
#define W_SCROLL_MOVE(n, x, y) new_scroll_move(n, x, y)
#define W_SCROLL_CAMERA(n, sp, r1, r2) (bgc_gfx_state.scroll_extra[(n)].speed = (sp), bgc_gfx_state.scroll_extra[(n)].region1 = (r1), bgc_gfx_state.scroll_extra[(n)].region2 = (r2))
#define W_CURSOR(p) new_cursor_set(p)
#include "frame_scene.inc"
void new_frame_scene(unsigned seed, uint32_t *out) { frame_scene(seed, out); }
#undef W_BEGIN
#undef W_SETI
#undef W_SETD
#undef W_END
#define W_BEGIN(n)       new_col_begin(n)
#define W_SETI(i, n, v)  new_col_set_i(i, n, v)
#define W_SETD(i, n, v)  new_col_set_d(i, n, v)
#define W_END()          new_col_end()
void new_scrollmouse_scenario(unsigned seed, char *out, size_t cap) { make_graphs(); scrollmouse_scenario(seed, out, cap); new_col_free(); }
void new_cursor_scene(unsigned seed, uint32_t *out) { cursor_scene(seed, out); }
