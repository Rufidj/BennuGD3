/*
 * BGD3 - C benchmark equivalent to scripts/bgd3/bench/bench_sprites.prg
 *
 * Same scene: N 32x32 sprites that move, rotate, scale and change alpha every frame,
 * 1280x720 window, no vsync, same backend as BGD2 (SDL_gpu, GPU_BlitTransformX).
 *
 * Modes:
 *   raw      array of structs, for loop. Backend ceiling: no objects, no dispatcher.
 *   objects  each sprite is a libbgdcore object (passes by priority,
 *            exec callback, frame hook that draws). Measures the cost of the object model.
 *
 * Known differences with BGD2 (the BGD2 benchmark is MORE expensive in these):
 *   - BGD2 sorts the render list by z every frame; here there is no z order.
 *   - BGD2 reads fields by locdata offset and keeps regions/clip per object.
 *   - BGD2 runs bytecode for each sprite; here it is native code.
 *
 * Usage: bench_sprites_c [raw|objects] [N=1000] [FRAMES=300]
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL.h>
#include <SDL_gpu.h>
#include <GL/gl.h>
#include <bgdcore/bgdcore.h>

typedef struct { double x, y, dx, dy, size; int64_t angle; int alpha; } spr;

static GPU_Target *scr;
static GPU_Image  *img;
static int W = 1280, H = 720;

static inline void spr_update(spr *s) {
    s->x += s->dx; s->y += s->dy;
    if (s->x < 0 || s->x > W) s->dx = -s->dx;
    if (s->y < 0 || s->y > H) s->dy = -s->dy;
    s->angle += 1000;
    s->size  = 80 + (s->angle / 1000) % 40;
    s->alpha = (int)(128 + (s->angle / 1000) % 127);
}

static inline void spr_draw(const spr *s) {
    float sc = (float)(s->size / 100.0);
    GPU_SetRGBA(img, 255, 255, 255, (Uint8)s->alpha);
    GPU_BlitTransformX(img, NULL, scr, (float)(int)s->x, (float)(int)s->y, 16, 16,
                       (float)s->angle / -1000.0f, sc, sc);
}

static void begin_frame(void) { GPU_Clear(scr); }
static void end_frame(void)   { GPU_Flip(scr); }

static double now_ms(void) { return (double)SDL_GetPerformanceCounter() * 1000.0 / (double)SDL_GetPerformanceFrequency(); }

/* ---- objects mode -------------------------------------------------------- */
static spr *sprites;
static int64_t frames_total, frame_no; static double t0;

static int obj_exec(bgc_instance *o) { spr_update((spr *)o->user); return 100; }

static void frame_hook_draw(void *ud) {
    (void)ud;
    begin_frame();
    for (bgc_instance *o = bgc_instance_first(); o; o = bgc_instance_next(o)) spr_draw((spr *)o->user);
    end_frame();
    if (frame_no == 0) t0 = now_ms();
    if (++frame_no > frames_total) bgc_quit(0);
}

int main(int argc, char **argv) {
    const char *mode = argc > 1 ? argv[1] : "raw";
    int n = argc > 2 ? atoi(argv[2]) : 1000;
    frames_total = argc > 3 ? atoi(argv[3]) : 300;
    int objects = !strcmp(mode, "objects");
    if (!objects && strcmp(mode, "raw")) { fprintf(stderr, "mode: raw|objects\n"); return 2; }

    scr = GPU_Init(W, H, SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL);
    if (!scr) { fprintf(stderr, "GPU_Init failed\n"); return 1; }
    SDL_GL_SetSwapInterval(0);                         /* same as BGD2 with waitvsync = 0 */

    SDL_Surface *sf = SDL_CreateRGBSurfaceWithFormat(0, 32, 32, 32, SDL_PIXELFORMAT_RGBA32);
    SDL_FillRect(sf, NULL, SDL_MapRGBA(sf->format, 255, 128, 0, 255));
    img = GPU_CopyImageFromSurface(sf); SDL_FreeSurface(sf);
    GPU_SetSnapMode(img, GPU_SNAP_NONE);

    srand(1234);
    sprites = calloc(n, sizeof *sprites);
    for (int i = 0; i < n; i++) {
        sprites[i].x = rand() % W; sprites[i].y = rand() % H; sprites[i].dx = 1.5; sprites[i].dy = 1.0;
        sprites[i].size = 100; sprites[i].alpha = 255;
    }

    double ms;
    if (!objects) {
        spr_update(&sprites[0]); /* warm up */
        begin_frame(); for (int i = 0; i < n; i++) spr_draw(&sprites[i]); end_frame();
        double t = now_ms();
        for (int64_t f = 0; f < frames_total; f++) {
            for (int i = 0; i < n; i++) spr_update(&sprites[i]);
            begin_frame(); for (int i = 0; i < n; i++) spr_draw(&sprites[i]); end_frame();
        }
        if (getenv("BGC_FINISH")) glFinish();
        ms = now_ms() - t;
    } else {
        if (bgc_init(NULL) != 0) { fprintf(stderr, "bgc_init: %s\n", bgc_last_error()); return 1; }
        bgc_frame_hook_add(9000, frame_hook_draw, NULL);
        for (int i = 0; i < n; i++) {
            bgc_instance_desc d; memset(&d, 0, sizeof d);
            d.type = 1; d.user = &sprites[i]; d.exec = obj_exec;
            if (!bgc_instance_create(&d)) { fprintf(stderr, "create: %s\n", bgc_last_error()); return 1; }
        }
        bgc_run();
        if (getenv("BGC_FINISH")) glFinish();
        ms = now_ms() - t0;
        if (getenv("BGC_STATS")) { bgc_stats st; bgc_get_stats(&st); fprintf(stderr, "passes=%lld execs=%lld frames=%lld\n", (long long)st.passes, (long long)st.execs, (long long)st.frames); }
        bgc_shutdown();
    }
    printf("BENCHC mode=%s sprites=%d frames=%lld ms=%.0f\n", mode, n, (long long)frames_total, ms);
    GPU_Quit();
    return 0;
}
