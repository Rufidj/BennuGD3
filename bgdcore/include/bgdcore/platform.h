/*
 * libbgdcore - plataforma: eventos de SDL (lista blanca) y puente de ficheros a SDL_RWops.
 * Necesita SDL2 (BGC_WITH_SDL2). Port de libsdlhandler de BGD2.
 */
#ifndef BGDCORE_PLATFORM_H
#define BGDCORE_PLATFORM_H

#include <stdint.h>
#include <bgdcore/export.h>
#include <bgdcore/config.h>
#include <bgdcore/file.h>

BGC_BEGIN_DECLS

#ifdef BGC_WITH_SDL2

/* Inicializa el subsistema de eventos de SDL, instala el filtro y registra en el dispatcher el hook que bombea los
 * eventos (prioridad 5000, igual que BGD2). Lo hace bgc_init() con BGC_INIT_PLATFORM / BGC_INIT_INPUT. */
BGC_API int  bgc_platform_init(void);
BGC_API void bgc_platform_shutdown(void);
BGC_API int  bgc_platform_is_initialized(void);

/* SDL descarta todo evento que no este en la lista blanca. Los modulos (input, gfx...) habilitan los que necesitan.
 * `type` son valores de SDL_EventType (p.ej. SDL_KEYDOWN = 0x300); solo se admiten tipos <= 0x1200 (como BGD2). */
BGC_API void bgc_platform_enable_event(uint32_t type);
BGC_API void bgc_platform_enable_event_range(uint32_t first, uint32_t last);
BGC_API int  bgc_platform_event_enabled(uint32_t type);

/* Pide a SDL que recoja los eventos pendientes (lo hace solo el hook, si se usa el dispatcher). */
BGC_API void bgc_platform_pump(void);

/* 0 = la plataforma, el input y los timers NO registran ganchos de frame: el llamador ejecuta cada paso en su orden (lo usa
 * la capa BGD, cuyos handler_hooks marcan el orden). Hay que fijarlo antes de inicializarlos. Por defecto 1. */
BGC_API void bgc_set_auto_hooks(int on);

#endif /* BGC_WITH_SDL2 */

BGC_END_DECLS

/* EXEC: esperar o no al programa lanzado */
#define BGC_P_WAIT    0
#define BGC_P_NOWAIT  1

#endif
