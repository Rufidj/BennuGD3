/* Mundo "original": libbggfx de BGD2 tal cual (backend SDL_Renderer, software), con el "interprete" sustituido por stubs. */
#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <SDL.h>
#include "bgddl.h"
#include "libbggfx.h"
#include "world.h"
#include "colworld.h"
#include "drworld.h"
#include "file_div.h"

/* --- lo que libbggfx pide al runtime de BGD2 --- */
DLVARFIXUP libbggfx_globals_fixup[128];
DLVARFIXUP libbggfx_locals_fixup[64];
static int64_t fake_cells[128][8];
int64_t system_paused = 0, debugger_show_console = 0;
char *appname = "diff-orig";
/* --- instancias falsas: un bloque de locals con un "slot" de 8 bytes por nombre de local (ver orig_slot) --- */
#include "orig_locals.inc"
#define MAX_FAKE 64
#define MAX_SLOTS 128
static const char *slot_names[MAX_SLOTS]; static int nslots = 0;
static int slot_of(const char *n) { for (int i = 0; i < nslots; i++) if (!strcmp(slot_names[i], n)) return i; slot_names[nslots] = n; return nslots++; }
static INSTANCE fake[MAX_FAKE]; static int nfake = 0;
static uint8_t fake_loc[MAX_FAKE][MAX_SLOTS * 8];
INSTANCE *first_instance = NULL;
INSTANCE *instance_get(int64_t id) { for (int i = 0; i < nfake; i++) if (*(int64_t *)&fake_loc[i][slot_of("PROCESS_ID") * 8] == id) return &fake[i]; return NULL; }
INSTANCE *instance_get_by_type(uint64_t itype, INSTANCE **context) {
    INSTANCE *i;
    if (!context || !itype) return NULL;
    if (!*context) { i = NULL; for (int k = nfake - 1; k >= 0; k--) if ((uint64_t)*(int64_t *)&fake_loc[k][slot_of("PROCESS_TYPE") * 8] == itype) { i = &fake[k]; break; } }
    else if ((i = *context) == (INSTANCE *)-1) return (*context = NULL);
    if (i) { *context = i->next_by_type ? i->next_by_type : (INSTANCE *)-1; return i; }
    return (*context = NULL);
}
int orig_slot_index(const char *name) { return slot_of(name); }
void *orig_slot(int inst, const char *name) { return &fake_loc[inst][slot_of(name) * 8]; }
int orig_instance_id(int inst) { return (int)*(int64_t *)orig_slot(inst, "PROCESS_ID"); }
void orig_instances_reset(int n) {                         /* orden general: la mas nueva primero, como la lista de BGD2 */
    nfake = n; first_instance = NULL;
    memset(fake, 0, sizeof fake); memset(fake_loc, 0, sizeof fake_loc);
    for (int i = 0; i < n; i++) { fake[i].locdata = fake_loc[i]; *(int64_t *)orig_slot(i, "PROCESS_ID") = 0x10000 + i; }
    for (int i = 0; i < n; i++) { fake[i].next = (i > 0) ? &fake[i - 1] : NULL; }
    if (n) first_instance = &fake[n - 1];
}
void orig_instances_link_types(void) {                     /* lista por tipo, la mas nueva primero */
    for (int i = 0; i < nfake; i++) {
        fake[i].next_by_type = NULL;
        int64_t t = *(int64_t *)orig_slot(i, "PROCESS_TYPE");
        for (int k = i - 1; k >= 0; k--) if (*(int64_t *)orig_slot(k, "PROCESS_TYPE") == t) { fake[i].next_by_type = &fake[k]; break; }
    }
}
const char *string_get(int64_t id) { (void)id; return ""; }
void _string_ntoa(char *p, int64_t n)  { snprintf(p, 24, "%lld", (long long)n); }
void _string_utoa(char *p, uint64_t n) { snprintf(p, 24, "%llu", (unsigned long long)n); }
void _string_ptoa(char *p, void *q)    { snprintf(p, 24, "%016llX", (unsigned long long)(uintptr_t)q); }
unsigned long bgdrtm_ptimer_get_ticks_us(void) { return 0; }

int orig_world_init(void) {
    for (int i = 0; i < 128; i++) { libbggfx_globals_fixup[i].data_offset = fake_cells[i]; libbggfx_globals_fixup[i].size = 8; }
    fake_cells[SCALE_RESOLUTION][0] = -1;                      /* screen.scale_resolution = -1 (valor por defecto del DCB) */
    fake_cells[TEXT_REGIONID][0] = -1; fake_cells[TEXT_Z][0] = -512; fake_cells[TEXT_ALPHA][0] = 255;
    fake_cells[TEXT_COLORR][0] = fake_cells[TEXT_COLORG][0] = fake_cells[TEXT_COLORB][0] = 255;
    fake_cells[TEXT_BLEND_MODE][0] = BLEND_DISABLED;
    fake_cells[WINDOW_STATUS][0] = fake_cells[FOCUS_STATUS][0] = fake_cells[MOUSE_STATUS][0] = 1;
    SDL_setenv("SDL_VIDEODRIVER", "dummy", 0);
#define FIX_BG(n) libbggfx_locals_fixup[n].data_offset = (void *)(intptr_t)(slot_of(#n) * 8);
    BGGFX_LOCALS(FIX_BG)
    grlib_init();
    gr_video_init();
    gr_font_init();
    gr_fade_initalize();
    if (gr_set_mode(SCN_W, SCN_H, 0) < 0) return -1;
    return 0;
}

#include "scene.inc"
int orig_world_run(int n, uint32_t *out) { return scene_run(n, out); }

#include "loaders.inc"
int orig_loader_digest(int kind, const char *path, uint64_t *h, int *nobjs, int *npix) { return loader_digest(kind, path, h, nobjs, npix); }

/* ---- colision ---- */
#define W_BEGIN(n)       orig_col_begin(n)
#define W_SETI(i, n, v)  orig_col_set_i(i, n, v)
#define W_SETD(i, n, v)  orig_col_set_d(i, n, v)
#define W_END()          orig_col_end()
#define W_CALL(my, id, res) orig_col_call(my, id, res)
#define W_INDEX(r)       ((r) - 0x10000)
#define W_ID(i)          orig_instance_id(i)
#define W_MOUSE(x, y)    orig_col_mouse(x, y)
#define W_M(op) orig_m_##op
#define W_GLYPH(op) orig_glyph_##op
#include "col_scene.inc"
void orig_col_scenario(unsigned seed, char *out, size_t cap) { orig_col_init(); make_graphs(); col_scenario(seed, out, cap); }

/* ---- objetos de dibujo ---- */
#define W_DR(op) orig_dr_##op
#define W_MAP(op) orig_map_##op
#include "draw_scene.inc"
void orig_drawobj_scene(unsigned seed, uint32_t *out) { drawobj_scene(seed, out); }
void orig_math_scenario(unsigned seed, char *out, size_t cap) { orig_col_init(); make_graphs(); math_scenario(seed, out, cap); }
void orig_blockcopy_scene(unsigned seed, uint32_t *out) { blockcopy_scene(seed, out); }
int orig_loadimg_digest(const char *path, uint64_t *h, int *npix) { return loadimg_digest(path, h, npix); }
void orig_region_scenario(unsigned seed, char *out, size_t cap) { orig_col_init(); make_graphs(); region_scenario(seed, out, cap); }
void orig_glyph_scenario(const char *fnt, char *out, size_t cap) { glyph_scenario(fnt, out, cap); }

static void scrollmouse_scenario(unsigned seed, char *out, size_t cap);
/* ---- frames completos ---- */
static SCROLL_EXTRA_DATA orig_scroll_extra[64];
static int64_t fr_obj[MAX_FAKE];
static void orig_background(int64_t graph) {
    fake_cells[BACKGROUND_FILE][0] = 0; fake_cells[BACKGROUND_GRAPH][0] = graph;
    fake_cells[BACKGROUND_COLORR][0] = fake_cells[BACKGROUND_COLORG][0] = fake_cells[BACKGROUND_COLORB][0] = 255;
    fake_cells[BACKGROUND_FLAGS][0] = fake_cells[BACKGROUND_ANGLE][0] = 0;
    *(double *)&fake_cells[BACKGROUND_SIZE][0] = *(double *)&fake_cells[BACKGROUND_SIZEX][0] = *(double *)&fake_cells[BACKGROUND_SIZEY][0] = 100.0;
    fake_cells[BACKGROUND_BLEND_MODE][0] = BLEND_DISABLED;
}
static void orig_register(int n) { for (int i = 0; i < n; i++) fr_obj[i] = gr_new_object(0, draw_instance_info, draw_instance, &fake[i]); }
static void orig_unregister(int n) { for (int i = 0; i < n; i++) gr_destroy_object(fr_obj[i]); }
static void orig_scroll_setup(int n, int camera, int ratio, int x0, int y0, int z, int follows_unused) {
    SCROLL_EXTRA_DATA *d = &orig_scroll_extra[n];
    libbggfx_globals_fixup[SCROLLS].data_offset = orig_scroll_extra;
    memset(d, 0, sizeof *d);
    d->camera = camera; d->ratio = ratio; d->x0 = x0; d->y0 = y0; d->x1 = x0 / 2; d->y1 = y0 / 2; d->z = z; d->follows = -1;
    d->region1 = d->region2 = 0; d->alpha = d->color_r = d->color_g = d->color_b = 255;
    d->alpha2 = d->color_r2 = d->color_g2 = d->color_b2 = 255; d->blend_mode1 = d->blend_mode2 = BLEND_DISABLED;
    (void)follows_unused;
}
static void orig_scroll_move(int n, int x0, int y0) { orig_scroll_extra[n].x0 = x0; orig_scroll_extra[n].y0 = y0; orig_scroll_extra[n].x1 = y0; orig_scroll_extra[n].y1 = x0; }
#undef W_BEGIN
#undef W_SETI
#undef W_SETD
#undef W_END
#undef W_ID
#define W_BEGIN(n)       orig_col_begin(n)
#define W_SETI(i, n, v)  orig_col_set_i(i, n, v)
#define W_SETD(i, n, v)  orig_col_set_d(i, n, v)
#define W_END()          orig_col_end()
#define W_ID(i)          orig_instance_id(i)
#define W_BACKGROUND(g)  orig_background(g)
#define W_REGISTER(n)    orig_register(n)
#define W_UNREGISTER(n)  orig_unregister(n)
#define W_SCROLL_SETUP(n, tile, tile2, camera, ratio, x0, y0, z, f) orig_scroll_setup(n, camera, ratio, x0, y0, z, f)
#define W_SCROLL_MOVE(n, x, y) orig_scroll_move(n, x, y)
#define W_SCROLL_CAMERA(n, sp, r1, r2) (orig_scroll_extra[(n)].speed = (sp), orig_scroll_extra[(n)].region1 = (r1), orig_scroll_extra[(n)].region2 = (r2))
#define W_CURSOR(p) orig_cursor_set(p)
#include "frame_scene.inc"
void orig_frame_scene(unsigned seed, uint32_t *out) { orig_col_init(); frame_scene(seed, out); }
#undef W_BEGIN
#undef W_SETI
#undef W_SETD
#undef W_END
#define W_BEGIN(n)       orig_col_begin(n)
#define W_SETI(i, n, v)  orig_col_set_i(i, n, v)
#define W_SETD(i, n, v)  orig_col_set_d(i, n, v)
#define W_END()          orig_col_end()
void orig_scrollmouse_scenario(unsigned seed, char *out, size_t cap) { orig_col_init(); make_graphs(); scrollmouse_scenario(seed, out, cap); }
void orig_cursor_scene(unsigned seed, uint32_t *out) { orig_col_init(); { static int done; if (!done) { orig_cursor_init(); done = 1; } } cursor_scene(seed, out); }
