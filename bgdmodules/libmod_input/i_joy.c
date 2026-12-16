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

/* BGD3: el joystick es el de libbgdcore (comparado con el original de BGD2 en bgdcore/tests/test_diff_input). libmod_input llama a bgc_joy_* directamente. */

#include <stdio.h>
#include <SDL.h>

#include "bgddl.h"

#include "libmod_input.h"

#include <bgdcore/input.h>

/* ----------------------------------------------------------------- */

/* ----------------------------------------------------------------- */

void joy_init() {
    if ( bgc_input_joy_init() != 0 ) fprintf( stderr, "libmod_input: no se pudo iniciar el joystick\n" );
}

void joy_exit() {
    bgc_input_joy_exit();
}

void process_joy_events() {
    bgc_input_joy_process();
}
