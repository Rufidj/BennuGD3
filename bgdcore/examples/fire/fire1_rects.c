/* Version 1 (fire.prg): each frame draws 6000 filled rectangles with the drawing primitives (drawing objects). */
#include "fire_common.h"

static void scene_init(void) {}

static void scene_frame(void) {
    bgc_gfx_drawing_destroy_all();                                  /* draw_delete(0) */
    update_base();
    update_fire();
    bgc_gfx_drawing_color_a = 255;
    for (int y = 0; y < FH; y++)
        for (int x = 0; x < FW; x++) {
            int p = clampi(fire_buffer[y * FW + x], 0, NPAL - 1);
            bgc_gfx_drawing_color_r = pal_r[p]; bgc_gfx_drawing_color_g = pal_g[p]; bgc_gfx_drawing_color_b = pal_b[p];
            bgc_gfx_drawing_rectangle_filled(x * CELL, y * CELL, CELL, CELL);
        }
}

int main(int argc, char **argv) { return fire_main(argc, argv, "fire1 - rectangles"); }
