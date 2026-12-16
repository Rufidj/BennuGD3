/* FTIME de libmod_misc: strftime sobre la hora local, con los formatos de Linux tambien en Windows. No necesita SDL. */
#ifndef BGC_TIMEFMT_H
#define BGC_TIMEFMT_H

#include <stddef.h>
#include <stdint.h>
#include <bgdcore/export.h>

BGC_BEGIN_DECLS

/* Escribe en buf (siempre terminado en 0). Devuelve la longitud, 0 si no cabe o el formato no produce nada. */
BGC_API size_t bgc_format_time( char * buf, size_t size, const char * format, int64_t time );

BGC_END_DECLS

#endif
