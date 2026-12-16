/*
 * Plain C example: libbgdcore with no DCB and no interpreter. Objects with callbacks that move and are drawn as sprites.
 *
 *   sprites [n_objects] [n_frames]      (no arguments: 1000 objects, 300 frames)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bgdcore/bgdcore.h>

typedef struct { double vx, vy; bgc_render r; } mover;   /* the render belongs to the caller: it must live until bgc_instance_detach_render */

static int exec_sprite(bgc_instance *o) {
    bgc_render *r = (bgc_render *)o->render;
    mover *m = (mover *)o->user;
    r->x += m->vx; r->y += m->vy;
    if (r->x < 0 || r->x > 640) m->vx = -m->vx;
    if (r->y < 0 || r->y > 480) m->vy = -m->vy;
    r->angle += 1000;
    return 100;
}
static void free_user(bgc_instance *o) { bgc_instance_detach_render(o); free(o->user); }

static int64_t frames_left;
static void count_frames(void *ud) { (void)ud; if (--frames_left <= 0) bgc_quit(0); }

int main(int argc, char **argv) {
    int n = argc > 1 ? atoi(argv[1]) : 1000;
    frames_left = argc > 2 ? atoi(argv[2]) : 300;

    if (getenv("BGC_SOFTWARE")) bgc_gfx_set_software(1);   /* software rendering (SDL_Renderer backend only) */
    bgc_config cfg; memset(&cfg, 0, sizeof cfg);
    cfg.struct_size = sizeof cfg; cfg.flags = BGC_INIT_GFX | BGC_INIT_INPUT;
    if (bgc_init(&cfg) != 0) { fprintf(stderr, "bgc_init: %s\n", bgc_last_error()); return 1; }
    if (bgc_gfx_set_mode(640, 480, 0) < 0) { fprintf(stderr, "no video\n"); bgc_shutdown(); return 1; }

    bgc_graph *spr = bgc_gfx_bitmap_new_syslib(16, 16);          /* MAP_NEW: new graphic in library 0 */
    if (!spr) { fprintf(stderr, "could not create the graphic\n"); bgc_shutdown(); return 1; }
    bgc_gfx_drawing_color_b = 128;
    bgc_gfx_drawing_color_a = 255;
    for (int y = 0; y < 16; y++)
        for (int x = 0; x < 16; x++) {                           /* gradient: a 1x1 rectangle per pixel */
            bgc_gfx_drawing_color_r = x * 16;
            bgc_gfx_drawing_color_g = y * 16;
            bgc_gfx_draw_rectangle_filled(spr, NULL, x, y, 1, 1);
        }

    srand(1);
    for (int i = 0; i < n; i++) {
        bgc_instance_desc d; memset(&d, 0, sizeof d);
        d.type = 1; d.exec = exec_sprite; d.on_destroy = free_user;
        d.user = malloc(sizeof(mover));
        ((mover *)d.user)->vx = (rand() % 9) - 4; ((mover *)d.user)->vy = (rand() % 9) - 4;
        bgc_instance *o = bgc_instance_create(&d);
        bgc_render *r = &((mover *)d.user)->r;
        bgc_render_init(r);
        r->x = rand() % 640; r->y = rand() % 480; r->file = 0; r->graph = spr->code;
        bgc_instance_attach_render(o, r);
    }
    bgc_frame_hook_add(0, count_frames, NULL);

    bgc_timers[0] = 0;                                  /* TIMER[0]: hundredths of a second */
    bgc_run();
    printf("%d objects, %lld frames in %lld ms\n", n, (long long)(argc > 2 ? atoi(argv[2]) : 300), (long long)bgc_timers[0] * 10);
    bgc_shutdown();
    return 0;
}
