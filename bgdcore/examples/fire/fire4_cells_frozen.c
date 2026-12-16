/* Version 4 (fire4.prg): 6000 frozen instances; only the color of the cells written by UpdateFire changes. */
#include "fire_common.h"

static bgc_render cell_render[FW * FH];
static bgc_graph *cell_graph;

static int frozen_exec(bgc_instance *o) { (void)o; return 100; }
static void cell_free(bgc_instance *o) { bgc_instance_detach_render(o); }

static void write_cell(int idx, int val) {
    bgc_render *r = &cell_render[idx];
    r->color_r = pal_r[val]; r->color_g = pal_g[val]; r->color_b = pal_b[val];
}

static void scene_init(void) {
    cell_graph = bgc_gfx_bitmap_new_syslib(CELL, CELL);
    bgc_gfx_drawing_color_r = bgc_gfx_drawing_color_g = bgc_gfx_drawing_color_b = bgc_gfx_drawing_color_a = 255;
    bgc_gfx_draw_rectangle_filled(cell_graph, NULL, 0, 0, CELL, CELL);
    for (int gy = 0; gy < FH; gy++)
        for (int gx = 0; gx < FW; gx++) {
            int idx = gy * FW + gx;
            bgc_instance_desc d; memset(&d, 0, sizeof d);
            d.type = 1; d.exec = frozen_exec; d.on_destroy = cell_free;
            bgc_instance *o = bgc_instance_create(&d);
            bgc_render_init(&cell_render[idx]);
            cell_render[idx].file = 0; cell_render[idx].graph = cell_graph->code;
            cell_render[idx].x = gx * CELL + CELL / 2; cell_render[idx].y = gy * CELL + CELL / 2; cell_render[idx].alpha = 255;
            bgc_instance_attach_render(o, &cell_render[idx]);
        }
    fire_write_cb = write_cell;
}

static void scene_frame(void) {
    update_base();
    for (int x = 0; x < FW; x++) write_cell((FH - 1) * FW + x, fire_intensity);
    update_fire();
}

int main(int argc, char **argv) { return fire_main(argc, argv, "fire4 - frozen instances"); }
