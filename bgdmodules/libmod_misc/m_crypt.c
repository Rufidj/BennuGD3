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
#include <bgdcore/crypt.h>

#include "bgddl.h"

#include "libmod_misc.h"

/* BGD3: DES y 3DES estan en libbgdcore (bgdcore/crypt.h); ya no hace falta OpenSSL */

int64_t libmod_misc_crypt_new( INSTANCE * my, int64_t * params ) {
    return ( ( int64_t )( intptr_t ) bgc_crypt_create( params[0], ( const void * )( intptr_t ) params[1] ) );
}

/* --------------------------------------------------------------------------- */

int64_t libmod_misc_crypt_del( INSTANCE * my, int64_t * params ) {
    bgc_crypt_destroy( ( bgc_crypt * )( intptr_t ) params[0] );
    return 1;
}

/* --------------------------------------------------------------------------- */

#define PTR( n ) (( void * )( intptr_t ) params[n])

int64_t libmod_misc_crypt_encrypt( INSTANCE * my, int64_t * params ) {
    return bgc_crypt_encrypt( PTR( 0 ), PTR( 1 ), PTR( 2 ), params[3] );
}

/* --------------------------------------------------------------------------- */

int64_t libmod_misc_crypt_decrypt( INSTANCE * my, int64_t * params ) {
    return bgc_crypt_decrypt( PTR( 0 ), PTR( 1 ), PTR( 2 ), params[3] );
}

/* --------------------------------------------------------------------------- */

int64_t libmod_misc_crypt_encrypt2( INSTANCE * my, int64_t * params ) {
    return bgc_crypt_data( params[0], PTR( 1 ), PTR( 2 ), PTR( 3 ), params[4], 1 );
}

/* --------------------------------------------------------------------------- */

int64_t libmod_misc_crypt_decrypt2( INSTANCE * my, int64_t * params ) {
    return bgc_crypt_data( params[0], PTR( 1 ), PTR( 2 ), PTR( 3 ), params[4], 0 );
}

/* --------------------------------------------------------------------------- */
