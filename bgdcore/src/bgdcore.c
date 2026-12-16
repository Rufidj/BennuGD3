/* libbgdcore - init/shutdown, version y errores. */
#include <string.h>
#include <bgdcore/bgdcore.h>
#include "internal.h"

#ifdef __ORBIS__
#include <stdio.h>
#include <stdlib.h>
#include <orbis/libkernel.h>
#include <orbis/SystemService.h>

/* En PS4 un programa no puede terminar con _exit (SIGSYS): hay que pedir el cierre al sistema. */
static void ps4_exit(void) {
    fflush(NULL);
    sceSystemServiceLoadExec("exit", NULL);
    for (;;) sceKernelUsleep(1000000);
}
#endif

static int         g_initialized = 0;
static const char *g_error = "";

#ifdef BGC_WITH_SDL2
static void timers_hook(void *u) { (void)u; bgc_timers_advance(); }
#endif

void bgc__set_error(const char *msg) { g_error = msg ? msg : ""; }

const char *bgc_last_error(void)  { return g_error; }
const char *bgc_version(void)     { return BGC_VERSION_STRING; }
int         bgc_is_initialized(void) { return g_initialized; }

#ifdef BGC_WITH_AUDIO
static int g_audio;     /* el audio lo inicio bgc_init */
#endif

int bgc_init(const bgc_config *cfg) {
    if (g_initialized) { bgc__set_error("bgc_init: ya inicializado"); return -1; }
    if (cfg && cfg->struct_size != sizeof(bgc_config) && cfg->struct_size != 0) {
        bgc__set_error("bgc_init: struct_size de bgc_config incorrecto");
        return -1;
    }
    g_error = "";
#ifdef __ORBIS__
    static int exit_hooked;
    if (!exit_hooked) { exit_hooked = 1; atexit(ps4_exit); }
#endif
    bgc_ctype_init();
    bgc_fmath_init();
    if (bgc__instance_init() != 0) return -1;
    g_initialized = 1;

    if (cfg && (cfg->flags & (BGC_INIT_PLATFORM | BGC_INIT_INPUT | BGC_INIT_GFX))) {
#ifdef BGC_WITH_SDL2
#ifndef BGC_WITH_GFX
        if (cfg->flags & BGC_INIT_GFX) { bgc_shutdown(); bgc__set_error("bgc_init: esta compilacion de bgdcore no incluye gfx (BGC_WITH_GFX)"); return -1; }
#endif
        if (bgc_platform_init() != 0 || ((cfg->flags & BGC_INIT_INPUT) && bgc_input_init() != 0)
#ifdef BGC_WITH_GFX
            || ((cfg->flags & BGC_INIT_GFX) && bgc_gfx_init() != 0)
#endif
           ) {
            const char *err = bgc_last_error();
            bgc_shutdown();
            bgc__set_error(err);
            return -1;
        }
        bgc_timers_reset();
        if (bgc__auto_hooks) bgc_frame_hook_add(100, timers_hook, NULL);   /* prioridad del handler_hook de libmod_misc */
#else
        bgc_shutdown();
        bgc__set_error("bgc_init: esta compilacion de bgdcore no incluye SDL2 (BGC_WITH_SDL2)");
        return -1;
#endif
    }

    if (cfg && (cfg->flags & BGC_INIT_AUDIO)) {
#ifdef BGC_WITH_AUDIO
        bgc_audio_system_init();
        g_audio = 1;
        if (bgc_audio_init(44100, BGC_AUDIO_MODE_STEREO, 16) != 0) bgc__set_error("bgc_init: no se pudo abrir el audio");
#else
        bgc_shutdown();
        bgc__set_error("bgc_init: esta compilacion de bgdcore no incluye audio (BGC_WITH_AUDIO)");
        return -1;
#endif
    }
    return 0;
}

void bgc_shutdown(void) {
    if (!g_initialized) return;
    /* primero las instancias: sus on_destroy pueden usar graficos y audio, y su render se suelta con los graficos vivos */
    while (bgc_instance_first()) bgc_instance_destroy(bgc_instance_first());
#ifdef BGC_WITH_GFX
    bgc__gfx_release_resources();
    bgc_gfx_shutdown();
#endif
#ifdef BGC_WITH_AUDIO
    if (g_audio) {                      /* despues de graficos: el video tambien usa el audio */
        bgc_audio_release_all();
        bgc_audio_quit();
        bgc_audio_system_finalize();
        g_audio = 0;
    }
#endif
#ifdef BGC_WITH_SDL2
    bgc_frame_hook_remove(timers_hook, NULL);
    bgc_input_shutdown();
    bgc_platform_shutdown();
#endif
    bgc__instance_shutdown();
    g_initialized = 0;
}
