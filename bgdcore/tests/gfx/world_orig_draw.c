/* Mundo "original": m_draw.c de libmod_gfx llamado a traves de sus funciones exportadas. Sin __LIBBGFGX (como world_orig_col.c). */
#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <SDL.h>
#include "bgdrtm.h"
#include "bgddl.h"
#include "libmod_gfx.h"
#include "drworld.h"

#define FN(n) extern int64_t libmod_gfx_draw_##n(INSTANCE *my, int64_t *params);
FN(point) FN(line) FN(rectangle) FN(rectangle_filled) FN(circle) FN(circle_filled) FN(bezier)
FN(points) FN(lines) FN(rectangles) FN(rectangles_filled)
FN(drawing_z) FN(move_drawing) FN(delete_drawing) FN(drawing_rgba2) FN(drawing_blend_mode2) FN(drawing_z2)

int64_t orig_dr_new(int kind, const int64_t *p, int64_t z) {
    static int64_t (*const f[])(INSTANCE *, int64_t *) = { libmod_gfx_draw_point, libmod_gfx_draw_line, libmod_gfx_draw_rectangle,
        libmod_gfx_draw_rectangle_filled, libmod_gfx_draw_circle, libmod_gfx_draw_circle_filled, libmod_gfx_draw_bezier };
    static int64_t (*const m[])(INSTANCE *, int64_t *) = { libmod_gfx_draw_points, libmod_gfx_draw_lines, libmod_gfx_draw_rectangles,
        libmod_gfx_draw_rectangles_filled };
    int64_t q[9], zz[1] = { z };
    for (int i = 0; i < 9; i++) q[i] = p[i];
    libmod_gfx_draw_drawing_z(NULL, zz);
    /* El original guarda los puntos relativos de lineas y curvas como p - p1 + 1 (el extremo cae un pixel mas alla); el core
     * los guarda como p - p1. Se le pide un pixel menos para que ambos dibujen lo mismo. */
    if (kind == 1) for (int i = 2; i < 4; i++) q[i]--;
    if (kind == 6) for (int i = 2; i < 8; i++) q[i]--;
    if (kind >= 7) {
        /*
         * With SDL_Renderer the original frees the array of multiple objects on delete: pass it a heap copy so that
         * free() is valid.
         */
        size_t bytes = (size_t)p[0] * (kind < 9 ? sizeof(SDL_Point) : sizeof(SDL_Rect));
        void *copy = malloc(bytes);
        memcpy(copy, (const void *)(intptr_t)p[1], bytes);
        q[1] = (int64_t)(intptr_t)copy;
    }
    return kind < 7 ? f[kind](NULL, q) : m[kind - 7](NULL, q);   /* multiples: p[0] = cuenta, p[1] = puntero */
}
void orig_dr_move(int64_t h, int64_t x, int64_t y) { int64_t q[3] = { h, x, y }; libmod_gfx_draw_move_drawing(NULL, q); }
void orig_dr_delete(int64_t h) { int64_t q[1] = { h }; libmod_gfx_draw_delete_drawing(NULL, q); }
void orig_dr_color(int64_t h, int r, int g, int b, int a) { int64_t q[5] = { h, r, g, b, a }; libmod_gfx_draw_drawing_rgba2(NULL, q); }
void orig_dr_blend(int64_t h, int64_t mode) { int64_t q[2] = { h, mode }; libmod_gfx_draw_drawing_blend_mode2(NULL, q); }
void orig_dr_z(int64_t h, int64_t z) { int64_t q[2] = { h, z }; libmod_gfx_draw_drawing_z2(NULL, q); }

/* ---- m_map.c: solo las funciones usadas (el resto del modulo se descarta al enlazar con --gc-sections) ---- */
extern int64_t libmod_gfx_map_block_copy3(INSTANCE *my, int64_t *params);
extern int64_t libmod_gfx_map_put(INSTANCE *my, int64_t *params);
void orig_map_mapput(const int64_t *p) { int64_t q[6]; memcpy(q, p, sizeof q); libmod_gfx_map_put(NULL, q); }
extern int64_t gr_load_img(const char *mapname);
void orig_map_blockcopy(const int64_t *p) { int64_t q[16]; memcpy(q, p, sizeof q); libmod_gfx_map_block_copy3(NULL, q); }
int64_t orig_map_loadimg(const char *path) { return gr_load_img(path); }
