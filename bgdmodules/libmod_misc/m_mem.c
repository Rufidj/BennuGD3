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

#include <stdint.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <bgdcore/util.h>

#include "bgddl.h"

#include "libmod_misc.h"

/* BGD3: la memoria libre/total y los rellenos de 16/32/64 bits estan en libbgdcore (bgdcore/util.h). */

int64_t libmod_misc_mem_memory_free( INSTANCE * my, int64_t * params ) {
    return bgc_memory_free();
}

int64_t libmod_misc_mem_memory_total( INSTANCE * my, int64_t * params ) {
    return bgc_memory_total();
}

int64_t libmod_misc_mem_memcmp( INSTANCE * my, int64_t * params ) {
    return ( memcmp(( void * )( intptr_t )params[0], ( void * )( intptr_t )params[1], params[2] ) );
}

int64_t libmod_misc_mem_memmove( INSTANCE * my, int64_t * params ) {
    memmove(( void * )( intptr_t )params[0], ( void * )( intptr_t )params[1], params[2] );
    return 1;
}

int64_t libmod_misc_mem_memcopy( INSTANCE * my, int64_t * params ) {
    memcpy(( void * )( intptr_t )params[0], ( void * )( intptr_t )params[1], params[2] );
    return 1;
}

int64_t libmod_misc_mem_memset( INSTANCE * my, int64_t * params ) {
    memset(( void * )( intptr_t )params[0], params[1], params[2] );
    return 1;
}

int64_t libmod_misc_mem_memset16( INSTANCE * my, int64_t * params ) {
    bgc_mem_set16(( void * )( intptr_t )params[0], ( uint16_t )params[1], ( size_t )params[2] );
    return 1;
}

int64_t libmod_misc_mem_memset32( INSTANCE * my, int64_t * params ) {
    bgc_mem_set32(( void * )( intptr_t )params[0], ( uint32_t )params[1], ( size_t )params[2] );
    return 1;
}

int64_t libmod_misc_mem_memset64( INSTANCE * my, int64_t * params ) {
    bgc_mem_set64(( void * )( intptr_t )params[0], ( uint64_t )params[1], ( size_t )params[2] );
    return 1;
}

int64_t libmod_misc_mem_calloc( INSTANCE * my, int64_t * params ) {
    return (( int64_t ) ( intptr_t ) calloc( params[0], params[1] ) );
}

int64_t libmod_misc_mem_alloc( INSTANCE * my, int64_t * params ) {
    return (( int64_t ) ( intptr_t ) malloc( params[0] ) );
}

int64_t libmod_misc_mem_realloc( INSTANCE * my, int64_t * params ) {
    return (( int64_t ) ( intptr_t ) realloc(( void * )( intptr_t )params[0], params[1] ) );
}

int64_t libmod_misc_mem_free( INSTANCE * my, int64_t * params ) {
    free(( void * )( intptr_t )params[0] );
    return 1;
}

/* ----------------------------------------------------------------- */
