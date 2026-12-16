/*
 * Doom Fire en C puro sobre libbgdcore: parte comun a las cinco versiones (equivalentes a ../fire*.prg).
 * Mismo algoritmo, misma paleta y mismos controles que los .prg:  flechas = intensidad (+1/-1, +3/-3), ESC = salir.
 * Opciones:  --frames N   sale tras N frames e imprime una suma de comprobacion del buffer y los fps medios
 */
#ifndef FIRE_COMMON_H
#define FIRE_COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <bgdcore/bgdcore.h>

#define FW   100
#define FH   60
#define CELL 4
#define NPAL 36

static int fire_buffer[FW * FH];
static int fire_intensity = 35;
static uint8_t pal_r[NPAL], pal_g[NPAL], pal_b[NPAL];

/* una por variante */
static void scene_init(void);
static void scene_frame(void);
/* si no es NULL, UpdateFire avisa de cada celda escrita (la version con un proceso por celda) */
static void (*fire_write_cb)(int idx, int val) = NULL;

static void init_palette(void) {
    static const unsigned short raw[NPAL] = {
        0, 2114, 6178, 10338, 14498, 18658, 22818, 26882, 33123, 37284, 41476, 45573, 47621, 53828, 53860, 53860,
        51780, 51780, 51847, 49831, 49895, 49959, 50026, 47978, 48042, 48107, 46091, 46091, 46156, 46156, 46221,
        44173, 44237, 44238, 50543, 65535 };
    for (int i = 0; i < NPAL; i++) {                       /* RGB565 -> RGB888, igual que rgb565_to_argb8888 */
        int c = raw[i], r = (c >> 11) & 0x1F, g = (c >> 5) & 0x3F, b = c & 0x1F;
        pal_r[i] = (uint8_t)((r << 3) | (r >> 2));
        pal_g[i] = (uint8_t)((g << 2) | (g >> 4));
        pal_b[i] = (uint8_t)((b << 3) | (b >> 2));
    }
}

static void init_fire(void) {
    memset(fire_buffer, 0, sizeof fire_buffer);
    fire_intensity = 35;
    for (int x = 0; x < FW; x++) fire_buffer[(FH - 1) * FW + x] = fire_intensity;
}

static int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

static void update_base(void) {
    for (int x = 0; x < FW; x++) fire_buffer[(FH - 1) * FW + x] = fire_intensity;
}

static void update_fire(void) {
    for (int y = 1; y < FH; y++) {
        for (int x = 0; x < FW; x++) {
            int src = fire_buffer[y * FW + x];
            int decay = (int)bgc_rand_range(0, 3);                 /* rand(0, 3): una llamada por celda, como en los .prg */
            int dst = (y - 1) * FW + clampi(x - decay + 1, 0, FW - 1);
            int val = src > decay ? src - decay : 0;
            fire_buffer[dst] = val;
            if (fire_write_cb) fire_write_cb(dst, val);
        }
    }
}

static void read_keys(void) {
    if (bgc_key_pressed(BGC_KEY_UP))    fire_intensity = clampi(fire_intensity + 1, 0, 35);
    if (bgc_key_pressed(BGC_KEY_DOWN))  fire_intensity = clampi(fire_intensity - 1, 0, 35);
    if (bgc_key_pressed(BGC_KEY_RIGHT)) fire_intensity = clampi(fire_intensity + 3, 0, 35);
    if (bgc_key_pressed(BGC_KEY_LEFT))  fire_intensity = clampi(fire_intensity - 3, 0, 35);
}

static int     max_frames, frame_count;
static struct timespec t_start;

static int keep_alive_exec(bgc_instance *o) { (void)o; return 100; }

static void frame_hook(void *ud) {
    (void)ud;
    read_keys();
    scene_frame();
    if (bgc_key_pressed(BGC_KEY_ESC) || bgc_gfx_state.wm_info.exit_status) bgc_quit(0);
    if (max_frames && ++frame_count >= max_frames) bgc_quit(0);
}

static long checksum(void) {
    long cs = 0;
    for (int i = 0; i < FW * FH; i++) cs = (cs + (long)(i + 1) * fire_buffer[i]) % 1000003;
    return cs;
}

static int fire_main(int argc, char **argv, const char *title) {
    bgc_config cfg;
    for (int i = 1; i < argc; i++) if (!strcmp(argv[i], "--frames") && i + 1 < argc) max_frames = atoi(argv[++i]);

    memset(&cfg, 0, sizeof cfg);
    cfg.struct_size = sizeof cfg;
    cfg.flags = BGC_INIT_GFX | BGC_INIT_INPUT;
    if (bgc_init(&cfg) != 0) { fprintf(stderr, "bgc_init: %s\n", bgc_last_error()); return 1; }
    bgc_gfx_set_app_title(title);
    if (bgc_gfx_set_mode(FW * CELL, FH * CELL, 0) < 0) { fprintf(stderr, "no hay video\n"); bgc_shutdown(); return 1; }
    bgc_gfx_set_fps(0, 0);                                 /* sin limite, para medir */
    bgc_rand_seed(1);

    init_palette();
    init_fire();
    bgc_gfx_text_new_var(0, 2, 2, BGC_ALIGN_TOP_LEFT, &bgc_gfx_state.frame_info.fps, BGC_TEXT_INT);   /* write_var(... fps) */
    scene_init();
    bgc_frame_hook_add(0, frame_hook, NULL);
    { bgc_instance_desc d; memset(&d, 0, sizeof d); d.type = 1; d.exec = keep_alive_exec; bgc_instance_create(&d); }   /* bgc_run termina sin instancias */

    clock_gettime(CLOCK_MONOTONIC, &t_start);
    bgc_run();
    if (max_frames) {
        struct timespec t; double s;
        clock_gettime(CLOCK_MONOTONIC, &t);
        s = (t.tv_sec - t_start.tv_sec) + (t.tv_nsec - t_start.tv_nsec) / 1e9;
        printf("%s: frames=%d checksum=%ld fps=%.1f\n", title, frame_count, checksum(), frame_count / s);
    }
    bgc_shutdown();
    return 0;
}

#endif
