/*
 * Estabilidad: crear y destruir muchas veces graficos, fuentes, glifos, textos, scroll, instancias, audio y video, y arrancar y
 * parar el motor entero varias veces. No comprueba resultados visuales: esta pensado para ASan/UBSan y LeakSanitizer
 * (-DBGDCORE_SANITIZE=ON -DBGDCORE_TEST_LEAKS=ON).
 *
 *   test_stress <arbol con examples/> <directorio tests/data>
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bgdcore/bgdcore.h>
#include <bgdcore/gfx/glyph.h>

static int fails;
#define CHECK(c, what) do { if (!(c)) { fails++; fprintf(stderr, "FALLA %s:%d %s\n", __FILE__, __LINE__, what); } } while (0)

static const char *tree, *data;
static const char *path(const char *dir, const char *rel) {
    static char buf[4][1024];
    static int n;
    n = (n + 1) & 3;
    snprintf(buf[n], sizeof buf[n], "%s/%s", dir, rel);
    return buf[n];
}

static int frames_left;
static void count_frames(void *ud) { (void)ud; if (--frames_left <= 0) bgc_quit(0); }
static void run_frames(int n) { frames_left = n; bgc_run(); }

typedef struct { bgc_render r; } sprite;
static int sprite_exec(bgc_instance *o) { ((bgc_render *)o->render)->x += 1; return 100; }
static void sprite_destroy(bgc_instance *o) { bgc_instance_detach_render(o); free(o->user); }
static bgc_instance *spawn(int64_t file, int64_t graph) {
    bgc_instance_desc d;
    sprite *s = calloc(1, sizeof *s);
    bgc_instance *o;
    memset(&d, 0, sizeof d);
    d.type = 1; d.exec = sprite_exec; d.on_destroy = sprite_destroy; d.user = s;
    o = bgc_instance_create(&d);
    bgc_render_init(&s->r);
    s->r.file = file; s->r.graph = graph; s->r.x = 50; s->r.y = 50;
    bgc_instance_attach_render(o, &s->r);
    return o;
}

static void graphs(void) {
    int i;
    for (i = 0; i < 50; i++) {
        bgc_graph *a = bgc_gfx_bitmap_new_syslib(32, 32), *b;
        CHECK(a != NULL, "map_new");
        if (!a) return;
        bgc_gfx_clear_as(a, (int)BGC_BGDCOLOR(255, 0, 0, 255));
        bgc_gfx_get_pixel(a, 1, 1);
        b = bgc_gfx_bitmap_clone(a);
        CHECK(b != NULL, "clone");
        if (b) { b->code = bgc_gfx_bitmap_next_code(); bgc_gfx_grlib_add_map(0, b); bgc_gfx_map_put(a, b, 4, 4); bgc_gfx_grlib_unload_map(0, b->code); }
        bgc_gfx_grlib_unload_map(0, a->code);
    }
}

static void loaders(void) {
    int i;
    for (i = 0; i < 5; i++) {
        int64_t fpg = bgc_gfx_load_fpg(path(tree, "examples/14-scroll/test.fpg"));
        int64_t map = bgc_gfx_load_map(path(data, "stress.map"));
        int64_t fnt = bgc_gfx_font_load_file(path(tree, "examples/06-font/res/fnt0.fnt"));
        CHECK(fpg >= 0, "load_fpg"); CHECK(map > 0, "load_map"); CHECK(fnt >= 0, "font_load");
        if (map > 0) bgc_gfx_grlib_unload_map(0, map);
        if (fpg >= 0) bgc_gfx_grlib_destroy(fpg);
        if (fnt >= 0) bgc_gfx_font_destroy(fnt);
    }
}

/* GLYPH_SET deja el glifo registrado en la libreria 0: destruir despues la fuente no puede dejar punteros colgando */
static void glyphs(void) {
    int i;
    for (i = 0; i < 5; i++) {
        int64_t fnt = bgc_gfx_font_load_file(path(tree, "examples/06-font/res/fnt0.fnt"));
        bgc_graph *g = bgc_gfx_bitmap_new_syslib(7, 11);
        int64_t code;
        CHECK(fnt >= 0 && g != NULL, "glyph: recursos");
        if (fnt < 0 || !g) return;
        bgc_gfx_clear_as(g, (int)BGC_BGDCOLOR(0, 255, 0, 255));
        if ((code = bgc_gfx_font_glyph_get(fnt, 'A')) > 0) bgc_gfx_grlib_unload_map(0, code);
        bgc_gfx_font_glyph_set(fnt, 'A', g);          /* sustituye un glifo cargado de fichero */
        bgc_gfx_font_glyph_set(fnt, 'A', g);          /* y despues uno puesto con GLYPH_SET */
        bgc_gfx_font_destroy(fnt);
        bgc_gfx_grlib_unload_map(0, g->code);
    }
}

/* destruir con bgc_gfx_bitmap_destroy un grafico de la libreria del sistema lo quita de ella (antes dejaba un puntero colgante) */
static void destroy_syslib(void) {
    bgc_graph *g = bgc_gfx_bitmap_new_syslib(8, 8);
    int64_t code;
    CHECK(g != NULL, "destroy: recurso");
    if (!g) return;
    code = g->code;
    CHECK(bgc_gfx_bitmap_get(0, code) == g, "destroy: el grafico esta en la libreria");
    bgc_gfx_bitmap_destroy(g);
    CHECK(bgc_gfx_bitmap_get(0, code) == NULL, "destroy: ya no queda un puntero colgante en la libreria");
    CHECK(bgc_gfx_grlib_unload_map(0, code) == 0, "destroy: descargar despues no libera dos veces");
}

/* funciones de acceso al estado (state_access.h): escriben en bgc_gfx_state, que sigue siendo accesible a mano */
static void state_access(void) {
    double x = 0, y = 0;
    bgc_gfx_scroll_set_pos(3, 12.5, -7.0);
    CHECK(bgc_gfx_scroll_get_pos(3, &x, &y) == 0 && x == 12.5 && y == -7.0 && bgc_gfx_state.scroll_extra[3].x0 == 12.5, "scroll: posicion");
    CHECK(bgc_gfx_scroll_get_pos(BGC_MAX_SCROLLS, &x, &y) == -1 && bgc_gfx_scroll_get_pos(-1, &x, &y) == -1, "scroll: indice fuera de rango");
    bgc_gfx_scroll_set_pos(BGC_MAX_SCROLLS, 1, 1);                      /* se ignora, no escribe fuera */
    bgc_gfx_scroll_set_ratio(3, 50); bgc_gfx_scroll_set_speed(3, 4); bgc_gfx_scroll_set_z(3, 99); bgc_gfx_scroll_set_follow(3, 2);
    bgc_gfx_scroll_set_camera(3, 0); bgc_gfx_scroll_set_camera_regions(3, 1, 2);
    CHECK(bgc_gfx_state.scroll_extra[3].ratio == 50 && bgc_gfx_state.scroll_extra[3].speed == 4 && bgc_gfx_state.scroll_extra[3].z == 99 &&
          bgc_gfx_state.scroll_extra[3].follows == 2 && bgc_gfx_state.scroll_extra[3].region1 == 1 && bgc_gfx_state.scroll_extra[3].region2 == 2, "scroll: ratio, speed, z, follow, regiones");
    bgc_gfx_text_set_default_color(1, 2, 3); bgc_gfx_text_set_default_alpha(77); bgc_gfx_text_set_default_z(-5); bgc_gfx_text_set_default_region(2);
    CHECK(bgc_gfx_state.text.color_r == 1 && bgc_gfx_state.text.color_g == 2 && bgc_gfx_state.text.color_b == 3 && bgc_gfx_state.text.alpha == 77 &&
          bgc_gfx_state.text.z == -5 && bgc_gfx_state.text.region == 2, "texto: valores por defecto");
    bgc_gfx_background_set_graph(4, 5); bgc_gfx_background_set_color(9, 8, 7); bgc_gfx_background_set_flags(3);
    CHECK(bgc_gfx_state.background.file == 4 && bgc_gfx_state.background.graph == 5 && bgc_gfx_state.background.color_b == 7 && bgc_gfx_state.background.flags == 3, "fondo");
    bgc_gfx_wm_request_exit();
    CHECK(bgc_gfx_wm_exit_requested() && bgc_gfx_state.wm_info.exit_status == 1, "wm: salida pedida");
    bgc_gfx_wm_clear_exit();
    CHECK(!bgc_gfx_wm_exit_requested(), "wm: salida anulada");
    /* se deja el estado como estaba */
    bgc_gfx_state_reset();
}

static void scene(void) {
    int64_t fpg = bgc_gfx_load_fpg(path(tree, "examples/14-scroll/test.fpg")), var = 0, t1, t2;
    bgc_instance *o[40];
    bgc_graph *g;
    int i, k;
    CHECK(fpg >= 0, "scene: fpg");
    for (k = 0; k < 5; k++) {
        bgc_gfx_scroll_start(0, fpg, 1, 0, 0, 0, 0, 0, 0);
        for (i = 0; i < 40; i++) o[i] = spawn(fpg, 100);
        t1 = bgc_gfx_text_new(0, 4, 4, BGC_ALIGN_TOP_LEFT, "texto");
        t2 = bgc_gfx_text_new_var(0, 4, 20, BGC_ALIGN_TOP_LEFT, &var, BGC_TEXT_INT);
        bgc_gfx_drawing_rectangle(1, 1, 10, 10);
        bgc_gfx_drawing_circle(20, 20, 5);
        bgc_gfx_fade_init(0, 0, 0, 255, 50, 0);
        run_frames(5);
        g = bgc_gfx_text_bitmap(0, "grafico de texto", 0);
        if (g) bgc_gfx_grlib_unload_map(0, g->code);   /* es de la libreria del sistema: no vale bitmap_destroy */
        for (i = 0; i < 40; i++) bgc_instance_destroy(o[i]);
        bgc_gfx_text_destroy(t1);
        bgc_gfx_text_destroy(t2);
        bgc_gfx_drawing_destroy_all();
        bgc_gfx_scroll_stop(0);
        run_frames(2);
    }
    if (fpg >= 0) bgc_gfx_grlib_destroy(fpg);
}

#ifdef BGC_WITH_AUDIO
static void audio(void) {
    int i;
    bgc_audio_system_init();
    for (i = 0; i < 3; i++) {
        int64_t s, m;
        if (bgc_audio_init(44100, BGC_AUDIO_MODE_STEREO, 16) != 0) { CHECK(0, "audio_init"); break; }
        s = bgc_audio_load_sound(path(tree, "examples/12-sound/res/fx/footstep-sfx-6.ogg"));
        m = bgc_audio_load_music(path(tree, "examples/12-sound/res/songs/SergeiMaloy_-_Inspiration_Background_Ambient.ogg"));
        CHECK(s != 0 && m != 0, "carga de audio");
        bgc_audio_play_sound(s, 0, -1);
        bgc_audio_play_music(m, 0);
        run_frames(3);
        bgc_audio_stop_sound(-1);
        bgc_audio_stop_music();
        bgc_audio_unload_sound(s);
        bgc_audio_unload_music(m);
        bgc_audio_quit();
    }
    bgc_audio_system_finalize();
}
#endif

#ifdef BGC_WITH_VIDEO
/* descargar mientras se reproduce: quedan paquetes de audio en las colas */
static void video(void) {
    int i;
    for (i = 0; i < 3; i++) {
        int64_t graph = 0;
        bgc_media *m = bgc_gfx_media_load(path(data, "video/clip420.ogv"), &graph, 5000);
        CHECK(m != NULL, "media_load");
        if (!m) return;
        bgc_gfx_media_play(m);
        run_frames(10);
        bgc_gfx_media_unload(m);
    }
}
#endif

/* procesos con grafico propiedad del motor: morir solos, matados o al cerrar el motor */
static int die_exec(bgc_instance *o) {
    bgc_render *r = bgc_gfx_instance_render(o);
    if (!r) return BGC_END;                              /* la que se quedo sin render */
    r->x += 1;
    return ++r->y > 52 ? BGC_END : 100;
}
static void owned(void) {
    int64_t fpg = bgc_gfx_load_fpg(path(tree, "examples/14-scroll/test.fpg"));
    bgc_instance_desc d;
    bgc_instance *o[30];
    int i, k;
    memset(&d, 0, sizeof d);
    d.type = 2; d.exec = die_exec;
    for (k = 0; k < 5; k++) {
        for (i = 0; i < 30; i++) CHECK((o[i] = bgc_gfx_instance_create(&d, fpg, 100, 50, 50)) != NULL, "instance_create con grafico");
        CHECK(bgc_gfx_instance_render(o[0])->x == 50, "render");
        bgc_instance_detach_render(o[1]);                 /* soltarlo a mano no debe perder ni liberar dos veces */
        bgc_instance_destroy(o[0]);
        bgc_gfx_fade_screen_off(10, 0);
        run_frames(6);                                    /* el resto muere solo */
        CHECK(bgc_instance_count() == 0, "todas muertas");
        bgc_gfx_fade_screen_on(10, 0);
    }
    CHECK(bgc_gfx_instance_render(NULL) == NULL, "render de NULL");
    if (fpg >= 0) bgc_gfx_grlib_destroy(fpg);
}

static int start(void) {
    bgc_config cfg;
    memset(&cfg, 0, sizeof cfg);
    cfg.struct_size = sizeof cfg;
    cfg.flags = BGC_INIT_GFX | BGC_INIT_INPUT;
    bgc_gfx_set_software(1);
    if (bgc_init(&cfg) != 0) { fprintf(stderr, "bgc_init: %s\n", bgc_last_error()); return -1; }
    if (bgc_gfx_set_mode(160, 120, 0) < 0) { fprintf(stderr, "no hay video\n"); bgc_shutdown(); return -1; }
    bgc_frame_hook_add(0, count_frames, NULL);
    return 0;
}
static void stop(void) { bgc_frame_hook_remove(count_frames, NULL); bgc_shutdown(); }

int main(int argc, char **argv) {
    int k;
    if (argc < 3) { fprintf(stderr, "uso: test_stress <arbol> <tests/data>\n"); return 2; }
    tree = argv[1]; data = argv[2];
    for (k = 0; k < 3; k++) {
        if (start() != 0) return 1;
        graphs();
        loaders();
        glyphs();
        destroy_syslib();
        state_access();
        scene();
        owned();
#ifdef BGC_WITH_AUDIO
        audio();
#endif
#ifdef BGC_WITH_VIDEO
        video();
#endif
        stop();
        printf("ciclo %d completo\n", k + 1);
    }
#ifdef BGC_WITH_AUDIO
    for (k = 0; k < 3; k++) {
        bgc_config cfg;
        memset(&cfg, 0, sizeof cfg);
        cfg.struct_size = sizeof cfg;
        cfg.flags = BGC_INIT_AUDIO;
        CHECK(bgc_init(&cfg) == 0 && bgc_audio_is_initialized(), "BGC_INIT_AUDIO");
        {
            int64_t snd = bgc_audio_load_sound(path(tree, "examples/12-sound/res/fx/footstep-sfx-6.ogg"));
            CHECK(snd != 0, "sonido");
            bgc_audio_play_sound(snd, 0, -1);
            bgc_audio_stop_sound(-1);
            bgc_audio_unload_sound(snd);                  /* bgc_shutdown no libera sonidos (hueco 13) */
        }
        bgc_shutdown();
        CHECK(!bgc_audio_is_initialized(), "audio cerrado");
    }
#endif
    /* sin liberar nada a mano: bgc_shutdown tiene que dejarlo limpio */
    for (k = 0; k < 3; k++) {
        if (start() != 0) return 1;
        {
            int64_t fpg = bgc_gfx_load_fpg(path(tree, "examples/14-scroll/test.fpg"));
            int64_t var = 7;
            bgc_gfx_load_map(path(data, "stress.map"));
            bgc_gfx_font_load_file(path(tree, "examples/06-font/res/fnt0.fnt"));
            bgc_gfx_bitmap_new_syslib(16, 16);
            bgc_gfx_text_new(0, 4, 4, BGC_ALIGN_TOP_LEFT, "queda puesto");
            bgc_gfx_text_new_var(0, 4, 20, BGC_ALIGN_TOP_LEFT, &var, BGC_TEXT_INT);
            bgc_gfx_scroll_start(0, fpg, 1, 0, 0, 0, 0, 0, 0);
            bgc_gfx_drawing_circle(20, 20, 5);
            spawn(fpg, 100);
            {
                bgc_instance_desc d;
                memset(&d, 0, sizeof d);
                d.type = 3; d.exec = sprite_exec;
                CHECK(bgc_gfx_instance_create(&d, fpg, 100, 10, 10) != NULL, "instancia que queda viva");
            }
            run_frames(3);
        }
        stop();
        printf("ciclo sin limpieza %d completo\n", k + 1);
    }
    printf(fails ? "%d fallos\n" : "ok\n", fails);
    return fails ? 1 : 0;
}
