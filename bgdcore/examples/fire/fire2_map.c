/* Versions 2 and 5 (fire2.prg, fire5.prg): the fire is painted pixel by pixel on a 100x60 map shown 4x enlarged. */
#include "fire_common.h"

static bgc_graph *fire_map;
static bgc_render fire_render;

static int show_exec(bgc_instance *o) { (void)o; return 100; }

static void scene_init(void) {
    bgc_instance_desc d; memset(&d, 0, sizeof d);
    fire_map = bgc_gfx_bitmap_new_syslib(FW, FH);
    d.type = 1; d.exec = show_exec;
    bgc_instance *o = bgc_instance_create(&d);
    bgc_render_init(&fire_render);
    fire_render.file = 0; fire_render.graph = fire_map->code;
    fire_render.x = FW * CELL / 2; fire_render.y = FH * CELL / 2;
    fire_render.size = 400;                                         /* 4x -> 400x240 */
    bgc_instance_attach_render(o, &fire_render);
}

static void scene_frame(void) {
    update_base();
    update_fire();
    bgc_gfx_drawing_color_a = 255;
    for (int y = 0; y < FH; y++)
        for (int x = 0; x < FW; x++) {
            int p = fire_buffer[y * FW + x];                        /* not clamped in fire2.prg: it never leaves 0..35 */
            bgc_gfx_drawing_color_r = pal_r[p]; bgc_gfx_drawing_color_g = pal_g[p]; bgc_gfx_drawing_color_b = pal_b[p];
            bgc_gfx_draw_point(fire_map, NULL, x, y);               /* draw_point on the map (drawing_map) */
        }
}

int main(int argc, char **argv) { return fire_main(argc, argv, "fire2/5 - enlarged 100x60 map"); }
