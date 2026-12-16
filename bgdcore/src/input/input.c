/*
 *  Copyright (C) SplinterGU (Fenix/BennuGD) (Since 2006)
 *  Copyright (C) 2002-2006 Fenix Team (Fenix)
 *  Copyright (C) 1999-2002 José Luis Cebrián Pagüe (Fenix)
 *
 *  This file is part of Bennu Game Development
 *
 *  This software is provided 'as-is', without any express or implied
 *  warranty. In no event will the authors be held liable for any damages
 *  arising from the use of this software.
 *
 *  Permission is granted to anyone to use this software for any purpose,
 *  including commercial applications, and to alter it and redistribute it
 *  freely, subject to the following restrictions:
 *
 *     1. The origin of this software must not be misrepresented; you must not
 *     claim that you wrote the original software. If you use this software
 *     in a product, an acknowledgment in the product documentation would be
 *     appreciated but is not required.
 *
 *     2. Altered source versions must be plainly marked as such, and must not be
 *     misrepresented as being the original software.
 *
 *     3. This notice may not be removed or altered from any source
 *     distribution.
 *
 */

/*
 * libbgdcore - input: estado, vida y actualizacion. Port de libbginput/libbginput.c de BGD2.
 */
#include <string.h>
#include <SDL.h>
#include <bgdcore/bgdcore.h>
#include "../internal.h"

bgc_input_state bgc__in;
struct bgc__view_s bgc__view = { 0, 0, 0.0, 0.0, 1.0, 1.0 };

static int g_initialized = 0;

const bgc_input_state *bgc_input_get_state(void) { return &bgc__in; }

void bgc_input_set_view(int width, int height, double off_x, double off_y, double scale_w, double scale_h) {
    bgc__view.width = width; bgc__view.height = height; bgc__view.off_x = off_x; bgc__view.off_y = off_y;
    bgc__view.scale_w = scale_w > 0.0 ? scale_w : 1.0;       /* evita dividir por 0 */
    bgc__view.scale_h = scale_h > 0.0 ? scale_h : 1.0;
}

static void hk_key(void *u)     { (void)u; bgc__key_process(); }
static void hk_mouse(void *u)   { (void)u; bgc__mouse_process(); }
static void hk_touch(void *u)   { (void)u; bgc__touch_process(); }
static void hk_joy(void *u)     { (void)u; bgc__joy_process(); }
static void hk_sensors(void *u) { (void)u; bgc__sensors_process(); }

/* Mismas prioridades que los handler_hooks de libbginput en BGD2 */
static const struct { int64_t prio; bgc_hook_fn fn; } hooks[] = {
    { 4900, hk_key }, { 4890, hk_mouse }, { 4880, hk_touch }, { 4870, hk_joy }, { 4860, hk_sensors }
};

int bgc_input_init(void) {
    size_t i;
    if (g_initialized) return 0;
    if (!bgc_platform_is_initialized() && bgc_platform_init() != 0) return -1;

    memset(&bgc__in, 0, sizeof bgc__in);
    bgc__in.mouse.x = bgc__in.mouse.y = 99999;      /* valor inicial de mouse.x/y en BGD2: fuera de la pantalla */
    if (bgc__key_init() != 0) return -1;
    bgc__mouse_init();
    bgc__touch_init();
    bgc__joy_init();
    bgc__sensors_init();

    if (bgc__auto_hooks)
        for (i = 0; i < sizeof hooks / sizeof hooks[0]; i++) bgc_frame_hook_add(hooks[i].prio, hooks[i].fn, NULL);
    g_initialized = 1;
    return 0;
}

void bgc_input_shutdown(void) {
    size_t i;
    if (!g_initialized) return;
    for (i = 0; i < sizeof hooks / sizeof hooks[0]; i++) bgc_frame_hook_remove(hooks[i].fn, NULL);
    bgc__sensors_exit();
    bgc__joy_exit();
    bgc__key_exit();
    g_initialized = 0;
}

int bgc_input_is_initialized(void) { return g_initialized; }

int  bgc_input_keyboard_init(void)    { return bgc__key_init(); }
void bgc_input_keyboard_exit(void)    { bgc__key_exit(); }
void bgc_input_keyboard_process(void) { bgc__key_process(); }
int  bgc_input_joy_init(void)         { return bgc__joy_init(); }
void bgc_input_joy_exit(void)         { bgc__joy_exit(); }
void bgc_input_joy_process(void)      { bgc__joy_process(); }
void bgc_input_touch_init(void)       { bgc__touch_init(); }
void bgc_input_touch_process(void)    { bgc__touch_process(); }
void bgc_input_sensors_init(void)     { bgc__sensors_init(); }
void bgc_input_sensors_exit(void)     { bgc__sensors_exit(); }
void bgc_input_sensors_process(void)  { bgc__sensors_process(); }
void bgc_input_mouse_init(void)       { bgc__mouse_init(); }
void bgc_input_mouse_process(void)    { bgc__mouse_process(); }
bgc_input_state *bgc_input_mutable_state(void) { return &bgc__in; }

void bgc_input_update(void) {
    if (!g_initialized) return;
    bgc_platform_pump();
    bgc__key_process();
    bgc__mouse_process();
    bgc__touch_process();
    bgc__joy_process();
    bgc__sensors_process();
}
