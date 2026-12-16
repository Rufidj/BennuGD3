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

/* --------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


#include <time.h>
#include <string.h>

#include <bgdcore/timer.h>
#include <bgdcore/timefmt.h>

#include "bgdrtm.h"

#include "xstrings.h"
#include "bgddl.h"

#include "libmod_misc.h"

#include "dlvaracc.h"

/* BGD3: el reloj, los timers y el formato de fecha estan en libbgdcore (bgdcore/timer.h, timefmt.h). */

/* --------------------------------------------------------------------------- */
/* Timer                                                                       */

int64_t libmod_misc_get_timer( INSTANCE * my, int64_t * params ) {
    return bgc_ticks();
}

/* --------------------------------------------------------------------------- */
/* Hora del dia                                                                */

int64_t libmod_misc_time( INSTANCE * my, int64_t * params ) {
    return ( int64_t ) time( NULL );
}

/* --------------------------------------------------------------------------- */

/* FTIME( format, time ): cadena con la fecha y hora locales */
int64_t libmod_misc_ftime( INSTANCE * my, int64_t * params ) {
    char buffer[128];
    int64_t ret;

    bgc_format_time( buffer, sizeof( buffer ), string_get( params[0] ), params[1] );
    string_discard( params[0] );

    ret = string_new( buffer );
    string_use( ret );
    return ret;
}

/* --------------------------------------------------------------------------- */

/* Los 10 timers globales (TIMER[0..9]): los avanza el core sobre la variable del DCB */
void libmod_misc_advance_timers( void ) {
    bgc_timers_hold = system_paused || debugger_show_console;
    bgc_timers_advance();
}

/* --------------------------------------------------------------------------- */
