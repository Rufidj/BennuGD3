/* Mundo "original": el dibujado del cursor de libbginput/i_mouse.c (solo mouse_init y lo que arrastra; el resto se descarta). */
#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <SDL.h>
#include "bgdrtm.h"
#include "bgddl.h"
#ifndef __LIBBGINPUT
#define __LIBBGINPUT                    /* hace visible el enum de globals */
#endif
#include "libbginput.h"
#include "colworld.h"

DLVARFIXUP libbginput_globals_fixup[128];
static int64_t cells[128][8];
void enableSDLEventRange(Uint32 first, Uint32 last) { (void)first; (void)last; }
extern void mouse_init(void);

void orig_cursor_init(void) {
    for (int i = 0; i < 128; i++) { libbginput_globals_fixup[i].data_offset = cells[i]; libbginput_globals_fixup[i].size = 8; }
    mouse_init();
}
void orig_cursor_set(const cursor_params *p) {
    cells[MOUSEX][0] = p->x; cells[MOUSEY][0] = p->y; cells[MOUSEZ][0] = p->z; cells[MOUSEFILE][0] = 0; cells[MOUSEGRAPH][0] = p->graph;
    cells[MOUSEANGLE][0] = p->angle; cells[MOUSEFLAGS][0] = p->flags; cells[MOUSEREGION][0] = p->region;
    memcpy(&cells[MOUSESIZE][0], &p->size, 8); memcpy(&cells[MOUSESIZEX][0], &p->size_x, 8); memcpy(&cells[MOUSESIZEY][0], &p->size_y, 8);
    cells[MOUSECLIPX][0] = p->cx; cells[MOUSECLIPY][0] = p->cy; cells[MOUSECLIPW][0] = p->cw; cells[MOUSECLIPH][0] = p->ch;
    cells[MOUSECENTERX][0] = p->centerx; cells[MOUSECENTERY][0] = p->centery;
    cells[MOUSEALPHA][0] = p->alpha; cells[MOUSECOLOR_R][0] = p->r; cells[MOUSECOLOR_G][0] = p->g; cells[MOUSECOLOR_B][0] = p->b;
    cells[MOUSE_BLEND_MODE][0] = p->blend;
}
