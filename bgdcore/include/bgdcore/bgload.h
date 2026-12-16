/*
 *  Carga en segundo plano (libbgload de BGD2): ejecuta fn(path) en un hilo y deja el resultado en *result.
 *  *result vale BGC_LOAD_WAITING hasta que termina; debe seguir siendo valido hasta entonces.
 *  Como en BGD2, las funciones de carga no estan protegidas entre hilos: el llamador decide que carga a la vez, y no debe cerrar
 *  el motor con cargas pendientes. Necesita SDL2.
 */
#ifndef BGC_BGLOAD_H
#define BGC_BGLOAD_H

#include <stdint.h>
#include <bgdcore/export.h>

BGC_BEGIN_DECLS

#define BGC_LOAD_WAITING (-2)

typedef int64_t ( *bgc_load_fn )( const char * path );

/* 0 si se lanza la carga; -1 si no (en ese caso *result queda a -1). */
BGC_API int bgc_load_async( bgc_load_fn fn, const char * path, int64_t * result );

BGC_END_DECLS

#endif
