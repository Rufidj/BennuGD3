/*
 * libbgdcore - estado global de gfx y componente de render de un objeto.
 *
 * Sustituyen a las variables globales del DCB (screen.*, frame_info.*, wm_info.*, text.*, background.*, scroll[]) y a los
 * locals de proceso (x, y, z, graph, angle, flags...) que libbggfx de BGD2 leia por offset. Los valores por defecto son
 * los que declaraba el DCB (libbggfx_exports.h).
 */
#ifndef BGDCORE_GFX_STATE_H
#define BGDCORE_GFX_STATE_H

#include <stddef.h>
#include <stdint.h>
#include <bgdcore/export.h>
#include <bgdcore/instance.h>
#include <bgdcore/gfx/render_layout.h>
#include <bgdcore/gfx/state_layout.h>

BGC_BEGIN_DECLS

/* ---- componente de render de un objeto ------------------------------------------------------------------- */

/*
 * Los dos componentes tienen EXACTAMENTE el layout de los bloques de locals que declaran los modulos de BGD2 (verificado con un
 * programa en BGD2): la capa BGD apunta o->render y o->collider dentro de la memoria de locals de la instancia, sin copiar.
 * Cada campo ocupa un hueco de 8 bytes; los punteros se guardan como enteros de 64 bits (portable a 32 bits y a big-endian).
 */

/* locals de libbggfx (desde `ctype`), 312 bytes */
typedef struct bgc_render {
    BGC_RENDER_FIELDS(BGC_LAYOUT_AS_C)
} bgc_render;

/* locals de colision de libmod_gfx (__collision_reserved, cshape, cbox, collision_info), 136 bytes */
typedef struct bgc_collider {
    BGC_COLLIDER_FIELDS(BGC_LAYOUT_AS_C)
} bgc_collider;

BGC_STATIC_ASSERT(sizeof(bgc_render) == 312, render_size);
BGC_STATIC_ASSERT(offsetof(bgc_render, x) == 24, render_x);
BGC_STATIC_ASSERT(offsetof(bgc_render, clip) == 144, render_clip);
BGC_STATIC_ASSERT(offsetof(bgc_render, alpha) == 192, render_alpha);
BGC_STATIC_ASSERT(offsetof(bgc_render, color_b) == 216, render_color_b);
BGC_STATIC_ASSERT(offsetof(bgc_render, reserved) == 224, render_reserved);
BGC_STATIC_ASSERT(offsetof(bgc_render, custom_blendmode) == 248, render_custom);
BGC_STATIC_ASSERT(offsetof(bgc_render, shader) == 296, render_shader);
BGC_STATIC_ASSERT(sizeof(bgc_collider) == 136, collider_size);
BGC_STATIC_ASSERT(offsetof(bgc_collider, shape) == 56, collider_shape);
BGC_STATIC_ASSERT(offsetof(bgc_collider, collider_cbox) == 96, collider_result);

/* Valores por defecto (los de los locals declarados en el DCB). */
BGC_API void bgc_render_init(bgc_render *r);

/* Asocia `r` al objeto y lo registra en la lista de dibujo (por z). Se retira solo al destruir el objeto. 0 / -1. */
BGC_API int  bgc_instance_attach_render(bgc_instance *o, bgc_render *r);
BGC_API void bgc_instance_detach_render(bgc_instance *o);

/* Componente de colision: lo necesita el objeto que PREGUNTA (bgc_gfx_collision) y el que quiera una caja virtual propia.
 * La memoria es del llamador. El recorrido se reinicia solo antes de cada ejecucion del objeto. */
BGC_API void bgc_collider_init(bgc_collider *c);
BGC_API void bgc_instance_attach_collider(bgc_instance *o, bgc_collider *c);   /* c NULL = quitar */

/*
 * Proceso con grafico (en BGD: graph=, x=, y=): crea la instancia de `desc` y le pone render y collider propiedad del motor,
 * que se liberan solos al destruirla. desc->user sigue siendo del llamador. NULL si falla (sin graficos iniciados, o lo mismo
 * que bgc_instance_create). Como bgc_instance_create, no la ejecuta; on_create se llama antes de que exista el render.
 */
BGC_API bgc_instance *bgc_gfx_instance_create(const bgc_instance_desc *desc, int64_t file, int64_t graph, double x, double y);

/* Render de una instancia (NULL si o es NULL o no tiene): bgc_gfx_instance_render(bgc_instance_get(id))->x */
BGC_API bgc_render *bgc_gfx_instance_render(const bgc_instance *o);

/* ---- fundidos ---------------------------------------------------------------------------------------------- */

/* FADE_ON / FADE_OFF de BGD: la pantalla aparece / se va a negro en `ms` milisegundos. region 0 = toda la pantalla.
 * bgc_gfx_state.fade_info.fading vale 1 mientras dura. */
BGC_API void bgc_gfx_fade_screen_on(int ms, int region);
BGC_API void bgc_gfx_fade_screen_off(int ms, int region);

/* ---- estado global ---------------------------------------------------------------------------------------- */

/*
 * El estado global de gfx tiene EXACTAMENTE el layout del bloque de globales de libbggfx en un DCB (screen ... scroll[63]),
 * medido en BGD2 y fijado abajo: dentro de cada estructura no hay relleno y cada
 * estructura empieza en multiplo de 8. Los punteros ocupan 64 bits en cualquier plataforma: (tipo *)(intptr_t)campo.
 * Asi la capa BGD puede enlazarlo sobre sus globales sin copiar (bgc_gfx_state_bind).
 */
#define BGC_STATE_BLOCK __attribute__((packed, aligned(8)))

typedef struct bgc_gfx_state_s {
    struct { BGC_SCREEN_FIELDS(BGC_LAYOUT_AS_C) } screen;
    struct { BGC_FRAME_INFO_FIELDS(BGC_LAYOUT_AS_C) } frame_info;
    struct { BGC_FADE_INFO_FIELDS(BGC_LAYOUT_AS_C) } fade_info;
    struct { BGC_WM_INFO_FIELDS(BGC_LAYOUT_AS_C) } wm_info;
    struct BGC_STATE_BLOCK { BGC_TEXT_FIELDS(BGC_LAYOUT_AS_C) } text;           /* valores por defecto de los textos nuevos */
    struct BGC_STATE_BLOCK { BGC_BACKGROUND_FIELDS(BGC_LAYOUT_AS_C) } background;
    bgc_scroll_extra_data scroll_extra[BGC_MAX_SCROLLS];
} bgc_gfx_state_s;

/* la struct global `mouse` (solo para documentar y comprobar su disposicion; el DCB la define con el mismo texto) */
typedef struct BGC_STATE_BLOCK bgc_gfx_mouse_globals { BGC_MOUSE_FIELDS(BGC_LAYOUT_AS_C) } bgc_gfx_mouse_globals;
BGC_STATIC_ASSERT(offsetof(bgc_gfx_mouse_globals, y) == 8, mouse_y);

BGC_STATIC_ASSERT(offsetof(bgc_gfx_state_s, frame_info)            ==  24, st_frame);
BGC_STATIC_ASSERT(offsetof(bgc_gfx_state_s, fade_info)             ==  56, st_fade);
BGC_STATIC_ASSERT(offsetof(bgc_gfx_state_s, wm_info)               ==  64, st_wm);
BGC_STATIC_ASSERT(offsetof(bgc_gfx_state_s, text)                  ==  96, st_text);
BGC_STATIC_ASSERT(offsetof(bgc_gfx_state_s, text.blendmode)        == 124, st_text_blend);
BGC_STATIC_ASSERT(offsetof(bgc_gfx_state_s, text.shader)           == 180, st_text_shader);
BGC_STATIC_ASSERT(offsetof(bgc_gfx_state_s, background)            == 200, st_back);
BGC_STATIC_ASSERT(offsetof(bgc_gfx_state_s, background.flags)      == 219, st_back_flags);
BGC_STATIC_ASSERT(offsetof(bgc_gfx_state_s, background.shader)     == 315, st_back_shader);
BGC_STATIC_ASSERT(offsetof(bgc_gfx_state_s, scroll_extra)          == 336, st_scroll);
BGC_STATIC_ASSERT(sizeof(bgc_scroll_extra_data)                    == 256, st_scroll_size);
BGC_STATIC_ASSERT(sizeof(bgc_gfx_state_s) == 336 + 256 * BGC_MAX_SCROLLS, st_size);

/* `bgc_gfx_state` es el estado en uso: el propio de la libreria o la memoria enlazada con bgc_gfx_state_bind. */
BGC_API extern bgc_gfx_state_s *bgc_gfx_state_ptr;
#define bgc_gfx_state (*bgc_gfx_state_ptr)

/* Usa `external` (con el layout de arriba, valida mientras se use gfx) como estado; NULL = el propio. No copia ni
 * inicializa: llamar antes de bgc_gfx_init no sirve si se quiere conservar su contenido (init pone los valores por defecto). */
BGC_API void bgc_gfx_state_bind(void *external);

/* Pone el estado a los valores por defecto. */
BGC_API void bgc_gfx_state_reset(void);

/* ---- vida ---------------------------------------------------------------------------------------------------- */

/* Los hace bgc_init() con BGC_INIT_GFX. Registran los hooks de frame de BGD2: 9500 espera de frame, 9000 dibujo, 4700 ventana. */
BGC_API int  bgc_gfx_init(void);
BGC_API void bgc_gfx_shutdown(void);
BGC_API int  bgc_gfx_is_initialized(void);

/* Texto enlazado a una variable (TEXT_STRING): el core no conoce el pool de strings del interprete; la capa 2 instala esto. */
typedef const char *(*bgc_gfx_string_fn)(int64_t id);
BGC_API void bgc_gfx_set_string_resolver(bgc_gfx_string_fn fn);
/* Congelar animaciones/fundidos/scroll (el depurador de BGD2 los paraba con debugger_show_console). 1 = congelado. */
typedef int (*bgc_gfx_hold_fn)(void);
BGC_API void bgc_gfx_set_hold_callback(bgc_gfx_hold_fn fn);
/* Default window title. */
BGC_API void bgc_gfx_set_app_title(const char *title);
/* Informational render messages. */
BGC_API void bgc_gfx_set_verbose(int on);
/* Render por software (SDL_Renderer sin OpenGL): permite dibujar sin GPU ni ventana real (p.ej. con SDL_VIDEODRIVER=dummy).
 * Solo con el backend SDL_RENDERER; hay que llamarla antes de bgc_gfx_set_mode(). */
BGC_API void bgc_gfx_set_software(int on);

BGC_END_DECLS

#endif
