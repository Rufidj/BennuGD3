/*
 *  BGLOAD_* (cargas en segundo plano): enlace de los modulos con el interprete.
 *  El hilo y el estado (-2 = esperando) los lleva libbgdcore (bgdcore/bgload.h).
 */
#ifndef __BGLOAD_H
#define __BGLOAD_H

#include <stdint.h>
#include <bgdcore/bgload.h>
#include "xstrings.h"

/* params[0] = nombre del fichero, params[1] = puntero al entero donde deja el resultado. -1 si no se puede lanzar. */
static inline int bgload( int64_t ( *fn )( void * ), int64_t * params ) {
    const char * file = ( const char * ) string_get( params[0] );
    int r = bgc_load_async( ( bgc_load_fn ) fn, file, ( int64_t * ) ( intptr_t ) params[1] );
    string_discard( params[0] );
    return r;
}

#endif
