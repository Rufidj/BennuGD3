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

/* BGD3: el teclado es el de libbgdcore (comparado con el original de BGD2 en bgdcore/tests/test_diff_input). Aqui solo se
 * sincronizan los globales keyboard.* con el estado del core, en los dos sentidos: lo que escriba el programa se respeta. */

#include <stdio.h>
#include <stdlib.h>
#include <SDL.h>

#include "bgddl.h"
#include "dlvaracc.h"

#include "libmod_input.h"

#include <bgdcore/input.h>
#include <bgdcore/platform.h>

/* ---------------------------------------------------------------------- */


/* ---------------------------------------------------------------------- */
/* HOTKEY_CALLBACK recibe un SDL_Keysym; el del core, un bgc_keysym: un trampolin por registro */

#define MAX_HOTKEYS 16

static HOTKEY_CALLBACK hotkeys[MAX_HOTKEYS];
static int nhotkeys = 0;

static int call_hotkey( int n, const bgc_keysym * k ) {
    SDL_Keysym s;
    SDL_zero( s );
    s.scancode = ( SDL_Scancode ) k->scancode;
    s.sym = ( SDL_Keycode ) k->sym;
    s.mod = k->mod;
    return hotkeys[n]( s );
}

#define HK( n ) static int hotkey_##n( const bgc_keysym * k ) { return call_hotkey( n, k ); }
HK( 0 ) HK( 1 ) HK( 2 ) HK( 3 ) HK( 4 ) HK( 5 ) HK( 6 ) HK( 7 )
HK( 8 ) HK( 9 ) HK( 10 ) HK( 11 ) HK( 12 ) HK( 13 ) HK( 14 ) HK( 15 )

static const bgc_hotkey_fn trampolines[MAX_HOTKEYS] = {
    hotkey_0, hotkey_1, hotkey_2, hotkey_3, hotkey_4, hotkey_5, hotkey_6, hotkey_7,
    hotkey_8, hotkey_9, hotkey_10, hotkey_11, hotkey_12, hotkey_13, hotkey_14, hotkey_15
};

void hotkey_add( int mod, int scancode, HOTKEY_CALLBACK callback ) {
    if ( nhotkeys >= MAX_HOTKEYS ) {
        fprintf( stderr, "hotkey_add: demasiados atajos (maximo %d)\n", MAX_HOTKEYS );
        return;
    }
    hotkeys[nhotkeys] = callback;
    bgc_hotkey_add( mod, scancode, trampolines[nhotkeys] );
    nhotkeys++;
}

/* ---------------------------------------------------------------------- */

void process_key_events() {
    bgc_input_state * st = bgc_input_mutable_state();

    st->keyboard.shift_status = GLOQWORD( libmod_input, SHIFTSTATUS );
    st->keyboard.ascii        = GLOQWORD( libmod_input, ASCII );
    st->keyboard.scancode     = GLOQWORD( libmod_input, SCANCODE );

    bgc_input_keyboard_process();

    GLOQWORD( libmod_input, SHIFTSTATUS ) = st->keyboard.shift_status;
    GLOQWORD( libmod_input, ASCII )       = st->keyboard.ascii;
    GLOQWORD( libmod_input, SCANCODE )    = st->keyboard.scancode;
}

/* ---------------------------------------------------------------------- */

void key_init() {
    if ( bgc_input_keyboard_init() != 0 ) fprintf( stderr, "libmod_input: no se pudo iniciar el teclado\n" );
}

void key_exit() {
    bgc_input_keyboard_exit();
    nhotkeys = 0;
}
