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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bgddl.h"

#include "bgdrtm.h"

#include "files.h"
#include "xstrings.h"

#include "libmod_misc.h"

#include "dlvaracc.h"
#include <bgdcore/strregex.h>

/* BGD3: la logica (REGEX, REGEX_REPLACE, SPLIT, JOIN) esta en libbgdcore (bgdcore/strregex.h). Aqui solo se pasan las cadenas
   del interprete y se guardan los grupos en las variables globales regex_reg[]. */

/* ----------------------------------------------------------------- */

static void fill_regex_reg( const char * str, const bgc_regex_groups * g ) {
    int64_t * regex_reg = ( int64_t * ) &GLOQWORD( libmod_misc, REGEX_REG );
    int n;

    for ( n = 0; n < g->count; n++ ) {
        string_discard( regex_reg[n] );
        regex_reg[n] = string_newa( str + g->start[n], g->end[n] - g->start[n] );
        string_use( regex_reg[n] );
    }
}

/** REGEX (STRING pattern, STRING string)
 *  Match a regular expresion to the given string. Fills the
 *  REGEX_REG global variables and returns the character position
 *  of the match or -1 if none found.
 */

int64_t libmod_misc_regex_regex( INSTANCE * my, int64_t * params ) {
    const char * reg = string_get( params[0] ), * str = string_get( params[1] );
    bgc_regex_groups g;
    int64_t result = bgc_regex_search( reg, str, &g );

    if ( result != -1 ) fill_regex_reg( str, &g );

    string_discard( params[0] );
    string_discard( params[1] );

    return result;
}

/** REGEX_REPLACE (STRING pattern, STRING string, STRING replacement)
 *  Match a regular expresion to the given string. For each
 *  match, substitute it with the given replacement. \0 - \9
 *  escape sequences are accepted in the replacement.
 *  Returns the resulting string. REGEX_REG variables are
 *  filled with information about the first match.
 */

int64_t libmod_misc_regex_regex_replace( INSTANCE * my, int64_t * params ) {
    const char * reg = string_get( params[0] ), * rep = string_get( params[1] ), * str = string_get( params[2] );
    bgc_regex_groups g;
    char * result = bgc_regex_replace( reg, str, rep, &g );
    int64_t result_string;

    if ( g.count ) fill_regex_reg( str, &g );

    string_discard( params[0] );
    string_discard( params[1] );
    string_discard( params[2] );

    result_string = string_new( result ? result : "" );
    string_use( result_string );
    free( result );

    return result_string;
}

/** SPLIT (STRING regex, STRING string, STRING POINTER array, INT array_size)
 *  Fills the given array with sections of the given string, using
 *  the given regular expression as separators. Returns the number
 *  of elements filled in the array.
 *
 */

int64_t libmod_misc_regex_split( INSTANCE * my, int64_t * params ) {
    const char * reg = string_get( params[0] ), * str = string_get( params[1] );
    int64_t * result_array = ( int64_t * )( intptr_t ) params[2];
    int64_t size = params[3];
    bgc_regex_piece * pieces = NULL;
    int64_t count = 0, n;

    if ( size > 0 ) pieces = malloc( size * sizeof( * pieces ) );
    if ( pieces ) {
        count = bgc_regex_split( reg, str, pieces, ( int ) size );
        for ( n = 0; n < count; n++ ) {
            result_array[n] = string_newa( str + pieces[n].start, pieces[n].len );
            string_use( result_array[n] );
        }
        free( pieces );
    }

    string_discard( params[0] );
    string_discard( params[1] );

    return count;
}

/** JOIN (STRING separator, STRING POINTER array, INT array_size)
 *  Joins an array of strings, given a separator. Returns the
 *  resulting string.
 */

int64_t libmod_misc_regex_join( INSTANCE * my, int64_t * params ) {
    const char * sep = string_get( params[0] );
    int64_t * string_array = ( int64_t * )( intptr_t ) params[1];
    int64_t count = params[2], n, result;
    const char ** items = malloc( ( count > 0 ? count : 1 ) * sizeof( * items ) );
    char * buffer;

    for ( n = 0; n < count; n++ ) items[n] = string_get( string_array[n] );
    buffer = bgc_regex_join( sep, items, count );
    free( items );

    result = string_new( buffer ? buffer : "" );
    free( buffer );
    string_use( result );
    return result;
}

/* ----------------------------------------------------------------- */
