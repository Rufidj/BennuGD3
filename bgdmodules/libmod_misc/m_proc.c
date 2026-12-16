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

#include <stdlib.h>
#include <stdio.h>

#include "bgdrtm.h"

#include "bgddl.h"
#include "instance.h"
#include "bgd_dispatch.h"

#include "xstrings.h"

#include "libmod_misc.h"
#include <bgdcore/rterror.h>

#include "dlvaracc.h"

/* ----------------------------------------------------------------- */
/* Interaccion entre procesos.
 *
 * BGD3: las senales, la pausa, LET_ME_ALONE, GET_ID y EXISTS estan en libbgdcore (bgdcore/instance.h). Los procesos del
 * interprete son objetos del core cuya cabecera (id, tipo, status...) es el principio de sus variables locales, asi que
 * aqui solo se traducen los parametros. Los valores de S_* y ALL_PROCESS coinciden con los BGC_SIGNAL_*. */

/** EXIT ()
 *  Leaves the program at next frame
 */

int64_t libmod_misc_proc_exit_0( INSTANCE * my, int64_t * params ) {
    exit_value = 0;
    must_exit = 1;
    return 1;
}

/* ----------------------------------------------------------------- */

int64_t libmod_misc_proc_exit_1( INSTANCE * my, int64_t * params ) {
    printf( "%s", string_get( params[0] ) );
    printf( "\n" );
    fflush( stdout );
    string_discard( params[0] );
    exit_value = 0;
    must_exit = 1;
    return 1;
}

/* --------------------------------------------------------------------------- */

int64_t libmod_misc_proc_exit( INSTANCE * my, int64_t * params ) {
    bgc_instance * o;

    for ( o = bgc_instance_first(); o; o = bgc_instance_next( o ) ) o->h->status = BGC_STATUS_KILLED;

    printf( "%s\n", string_get( params[0] ) );
    fflush( stdout );
    string_discard( params[0] );
    exit_value = params[1];
    must_exit = 1;
    return 1;
}

/* ----------------------------------------------------------------- */

int64_t libmod_misc_proc_running( INSTANCE * my, int64_t * params ) {
    return params[0] ? bgc_exists( params[0] ) : 0;
}

/* ----------------------------------------------------------------- */

int64_t libmod_misc_proc_signal( INSTANCE * my, int64_t * params ) {
    return bgc_signal( params[0], params[1], BGD_INSTANCE( my ) );
}

/* ----------------------------------------------------------------- */

int64_t libmod_misc_proc_signal_action( INSTANCE * my, int64_t * params ) {
    return my ? bgc_signal_action( BGD_INSTANCE( my ), params[0], params[1] ) : 1;
}

/* ----------------------------------------------------------------- */

int64_t libmod_misc_proc_signal_action3( INSTANCE * my, int64_t * params ) {
    return bgc_signal_action_target( params[0], params[1], params[2] );
}

/* ----------------------------------------------------------------- */

int64_t libmod_misc_proc_let_me_alone( INSTANCE * my, int64_t * params ) {
    bgc_let_me_alone( BGD_INSTANCE( my ) );
    return 1;
}

/* ----------------------------------------------------------------- */

int64_t libmod_misc_proc_get_id( INSTANCE * my, int64_t * params ) {
    return bgc_get_id( BGD_INSTANCE( my ), params[0] );
}

/* ----------------------------------------------------------------- */

int64_t libmod_misc_proc_get_status( INSTANCE * my, int64_t * params ) {
    bgc_instance * o = params[0] ? bgc_instance_get( BGC_FIRST_INSTANCE_ID + ( params[0] & 0xffff ) ) : NULL;
    return o ? o->h->status : 0;
}

/* ----------------------------------------------------------------- */

int64_t libmod_misc_proc_get_type( INSTANCE * my, int64_t * params ) {
    bgc_instance * o = params[0] ? bgc_instance_get( BGC_FIRST_INSTANCE_ID + ( params[0] & 0xffff ) ) : NULL;
    return o ? o->h->type : 0;
}

/* ----------------------------------------------------------------- */

int64_t libmod_misc_proc_pause0( INSTANCE * my, int64_t * params ) {
    system_paused = 1;
    bgc_pause_all( BGD_INSTANCE( my ) );
    return 0;
}

/* ----------------------------------------------------------------- */

int64_t libmod_misc_proc_resume0( INSTANCE * my, int64_t * params ) {
    system_paused = 0;
    bgc_resume_all();
    return 0;
}

/* ----------------------------------------------------------------- */

/* ----------------------------------------------------------------- */
/* ERROR_CODE() / ERROR_MESSAGE(): ultimo error de ejecucion (el que disparo ONERROR) */

int64_t libmod_misc_error_code( INSTANCE * my, int64_t * params ) {
    return bgc_rt_error_code();
}

int64_t libmod_misc_error_message( INSTANCE * my, int64_t * params ) {
    int64_t id = string_new( bgc_rt_error_message() );
    string_use( id );
    return id;
}
