/* Mundo "original", parte de colision: m_collision.c de libmod_gfx de BGD2, sobre instancias falsas (ver world_orig.c).
 * Este fichero se compila SIN __LIBBGFGX porque libmod_gfx.h y libbggfx.h definen enums con los mismos nombres. */
#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <SDL.h>
#include "bgdrtm.h"
#include "bgddl.h"
#include "libmod_gfx.h"
#include "orig_locals.inc"
#include "colworld.h"

DLVARFIXUP libmod_gfx_locals_fixup[64];
DLVARFIXUP libmod_gfx_globals_fixup[8];
static int64_t mouse_cells[2];

extern void *orig_slot(int inst, const char *name);
extern void orig_instances_reset(int n);
extern void orig_instances_link_types(void);
extern INSTANCE *instance_get(int64_t id);
extern int orig_instance_id(int inst);
extern int orig_slot_index(const char *name);
extern int64_t libmod_gfx_collision(INSTANCE *my, int64_t *params);

extern void init_cos_tables(void);
void orig_col_init(void) {
    init_cos_tables();
#define FIX_MG(n) libmod_gfx_locals_fixup[n].data_offset = (void *)(intptr_t)(orig_slot_index(#n) * 8);
    MODGFX_LOCALS(FIX_MG)
    libmod_gfx_globals_fixup[MOUSEX].data_offset = &mouse_cells[0];
    libmod_gfx_globals_fixup[MOUSEY].data_offset = &mouse_cells[1];
}

void orig_col_mouse(int64_t x, int64_t y) { mouse_cells[0] = x; mouse_cells[1] = y; }

void orig_col_begin(int n) {
    orig_instances_reset(n);
    for (int i = 0; i < n; i++) { *(int64_t *)orig_slot(i, "STATUS") = STATUS_RUNNING; *(int64_t *)orig_slot(i, "COLLISION_RESERVED_MODE") = -1; }
}
void orig_col_set_i(int i, const char *name, int64_t v) { *(int64_t *)orig_slot(i, name) = v; }
void orig_col_set_d(int i, const char *name, double v) { *(double *)orig_slot(i, name) = v; }
void orig_col_end(void) {
    orig_instances_link_types();
}

/* devuelve el id del otro objeto (o 0) y rellena el resultado */
int64_t orig_col_call(int my, int64_t id, col_result *res) {
    int64_t params[1]; params[0] = id;
    int64_t r = libmod_gfx_collision(instance_get(*(int64_t *)orig_slot(my, "PROCESS_ID")), params);
    res->collider_cbox = *(int64_t *)orig_slot(my, "COLLIDER_CBOX");
    res->collided_id = *(int64_t *)orig_slot(my, "COLLIDED_ID");
    res->collided_cbox = *(int64_t *)orig_slot(my, "COLLIDED_CBOX");
    res->penetration_x = *(int64_t *)orig_slot(my, "PENETRATION_X");
    res->penetration_y = *(int64_t *)orig_slot(my, "PENETRATION_Y");
    return r;
}

/* ---- geometria: m_mathgfx.c a traves de sus funciones exportadas ---- */
#define FN(n) extern int64_t libmod_gfx_##n(INSTANCE *my, int64_t *params);
FN(advance) FN(xadvance) FN(get_angle2) FN(get_dist2) FN(get_real_point3) FN(get_real_point2) FN(get_real_box_vertex3)

static int64_t dbits(double d) { int64_t v; memcpy(&v, &d, sizeof v); return v; }
static double bitsd(int64_t v) { double d; memcpy(&d, &v, sizeof d); return d; }
static INSTANCE *inst_of(int i) { return instance_get(orig_instance_id(i)); }
#define PTR(p) ((int64_t)(intptr_t)(p))

int64_t orig_m_angle(int i, int j) { int64_t q[2] = { orig_instance_id(i), orig_instance_id(j) }; return libmod_gfx_get_angle2(NULL, q); }
double orig_m_dist(int i, int j) { int64_t q[2] = { orig_instance_id(i), orig_instance_id(j) }; return bitsd(libmod_gfx_get_dist2(NULL, q)); }
int orig_m_point(int i, double px, double py, double *x, double *y) {
    int64_t q[5] = { orig_instance_id(i), dbits(px), dbits(py), PTR(x), PTR(y) };
    return (int)libmod_gfx_get_real_point3(NULL, q);
}
int orig_m_cpoint(int i, int64_t index, double *x, double *y) {
    int64_t q[4] = { orig_instance_id(i), index, PTR(x), PTR(y) };
    return (int)libmod_gfx_get_real_point2(NULL, q);
}
int orig_m_box(int i, int64_t code, double *vertices, int64_t *radius) {
    int64_t q[3] = { code, PTR(vertices), PTR(radius) };
    return (int)libmod_gfx_get_real_box_vertex3(inst_of(i), q);
}
void orig_m_advance(int i, double d) { int64_t q[1] = { dbits(d) }; libmod_gfx_advance(inst_of(i), q); }
void orig_m_xadvance(int i, int64_t angle, double d) { int64_t q[2] = { angle, dbits(d) }; libmod_gfx_xadvance(inst_of(i), q); }
void orig_m_position(int i, double *x, double *y) { *x = *(double *)orig_slot(i, "COORDX"); *y = *(double *)orig_slot(i, "COORDY"); }

/* ---- REGION_OUT (m_screen.c) y GLYPH_GET/SET (m_fnt.c) ---- */
FN(out_region) FN(get_glyph) FN(set_glyph)
int orig_m_regionout(int i, int64_t region) { int64_t q[2] = { orig_instance_id(i), region }; return (int)libmod_gfx_out_region(NULL, q); }
int64_t orig_glyph_get(int64_t font, int64_t c) { int64_t q[2] = { font, c }; return libmod_gfx_get_glyph(NULL, q); }
void orig_glyph_set(int64_t font, int64_t c, int64_t file, int64_t code) { int64_t q[4] = { font, c, file, code }; libmod_gfx_set_glyph(NULL, q); }
