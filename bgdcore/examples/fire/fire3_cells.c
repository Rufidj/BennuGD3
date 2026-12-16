/* Version 3 (fire3.prg): 6000 instances (one per cell), each 4x4 and tinted every frame with the buffer color. */
#include "fire_common.h"

typedef struct { bgc_render r; int idx; } cell;
static cell cells[FW * FH];
static bgc_graph *cell_graph;

static int cell_exec(bgc_instance *o) {
    cell *c = (cell *)o->user;
    int p = fire_buffer[c->idx];
    c->r.color_r = pal_r[p]; c->r.color_g = pal_g[p]; c->r.color_b = pal_b[p];
    return 100;
}
static void cell_free(bgc_instance *o) { bgc_instance_detach_render(o); }

static void scene_init(void) {
    cell_graph = bgc_gfx_bitmap_new_syslib(CELL, CELL);
    bgc_gfx_drawing_color_r = bgc_gfx_drawing_color_g = bgc_gfx_drawing_color_b = bgc_gfx_drawing_color_a = 255;
    bgc_gfx_draw_rectangle_filled(cell_graph, NULL, 0, 0, CELL, CELL);      /* map_clear(white) */
    for (int gy = 0; gy < FH; gy++)
        for (int gx = 0; gx < FW; gx++) {
            cell *c = &cells[gy * FW + gx];
            bgc_instance_desc d; memset(&d, 0, sizeof d);
            d.type = 1; d.exec = cell_exec; d.on_destroy = cell_free; d.user = c;
            bgc_instance *o = bgc_instance_create(&d);
            c->idx = gy * FW + gx;
            bgc_render_init(&c->r);
            c->r.file = 0; c->r.graph = cell_graph->code;
            c->r.x = gx * CELL + CELL / 2; c->r.y = gy * CELL + CELL / 2; c->r.alpha = 255;
            bgc_instance_attach_render(o, &c->r);
        }
}

static void scene_frame(void) { update_base(); update_fire(); }

int main(int argc, char **argv) { return fire_main(argc, argv, "fire3 - 6000 instances"); }
