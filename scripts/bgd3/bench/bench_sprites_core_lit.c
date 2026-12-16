/*
 * BGD3 - benchmark con libbgdcore REAL (objetos + dispatcher + render completo): la misma escena que
 * scripts/bgd3/bench/bench_sprites.prg. N sprites 32x32 que mueven, rotan, escalan y cambian alpha; sin limite de fps.
 * Uso: bench_sprites_core [N=1000] [FRAMES=300]
 * Compilar contra la libreria instalada:  cc -O2 bench_sprites_core.c $(pkg-config --cflags --libs bgdcore)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bgdcore/bgdcore.h>

typedef struct { double dx, dy; bgc_render r; } sprite_t;

static int exec_sprite(bgc_instance *o) {
    sprite_t *s = (sprite_t *)o->user;
    bgc_render *r = &s->r;
    r->x += s->dx; r->y += s->dy;
    if (r->x < 0 || r->x > 1280) s->dx = -s->dx;
    if (r->y < 0 || r->y > 720) s->dy = -s->dy;
    r->angle += 1000;
    r->size = 80 + (r->angle / 1000) % 40;
    r->alpha = (uint8_t)(128 + (r->angle / 1000) % 127);
    return 100;
}
static void free_sprite(bgc_instance *o) { bgc_instance_detach_render(o); free(o->user); }

static int frames_total = 300, frame_no;
static Uint32 t0, t1;
static int exec_main(bgc_instance *o) {
    if (frame_no == 1) t0 = SDL_GetTicks();                          /* el primer frame es la creacion */
    if (frame_no == 1 + frames_total) { t1 = SDL_GetTicks(); bgc_quit(0); }
    frame_no++;
    return 100;
}

int main(int argc, char **argv) {
    int n = argc > 1 ? atoi(argv[1]) : 1000;
    if (argc > 2) frames_total = atoi(argv[2]);

    bgc_config cfg; memset(&cfg, 0, sizeof cfg); cfg.struct_size = sizeof cfg; cfg.flags = BGC_INIT_GFX;
    if (bgc_init(&cfg) != 0 || bgc_gfx_set_mode(1280, 720, 0) < 0) { fprintf(stderr, "sin video: %s\n", bgc_last_error()); return 1; }
    bgc_gfx_set_fps(0, 0);

    bgc_graph *g = bgc_gfx_bitmap_new_syslib(32, 32);
    bgc_gfx_clear_as(g, (int)BGC_BGDCOLOR(255, 128, 0, 255));

    srand(1);
    for (int i = 0; i < n; i++) {
        sprite_t *s = (sprite_t *)calloc(1, sizeof *s);
        s->dx = 1.5; s->dy = 1.0;
        bgc_instance_desc d; memset(&d, 0, sizeof d);
        d.type = 2; d.exec = exec_sprite; d.on_destroy = free_sprite; d.user = s;
        bgc_instance *o = bgc_instance_create(&d);
        bgc_render_init(&s->r);
        s->r.x = rand() % 1281; s->r.y = rand() % 721; s->r.graph = g->code;
        bgc_instance_attach_render(o, &s->r);
    }
    bgc_instance_desc m; memset(&m, 0, sizeof m); m.type = 1; m.exec = exec_main;
    bgc_instance_create(&m);

    bgc_run();
    { SDL_Surface *sc = GPU_CopySurfaceFromTarget(bgc_gfx_gRenderer); bgc_gfx_draw_frame(); SDL_FreeSurface(sc); bgc_gfx_draw_objects(); sc = GPU_CopySurfaceFromTarget(bgc_gfx_gRenderer);
      long lit = 0; for (int y = 0; y < sc->h; y++) for (int x = 0; x < sc->w; x++) { Uint8 r,g,b,a; SDL_GetRGBA(*(Uint32*)((Uint8*)sc->pixels + y*sc->pitch + x*sc->format->BytesPerPixel), sc->format, &r,&g,&b,&a); lit += r > 16; }
      printf("LIT %dx%d %ld\n", sc->w, sc->h, lit); }
    printf("BENCH sprites=%d frames=%d ms=%u\n", n, frames_total, t1 - t0);
    bgc_shutdown();
    return 0;
}
