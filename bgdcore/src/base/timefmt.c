/*
 *  FTIME. Portado de libmod_misc/m_time.c.
 *
 *  Copyright (C) SplinterGU (Fenix/BennuGD) (Since 2006)
 *  Licencia zlib, como el original.
 */
#include <bgdcore/timefmt.h>
#include <string.h>
#include <time.h>

size_t bgc_format_time( char * buf, size_t size, const char * format, int64_t when ) {
    time_t tim = ( time_t ) when;
    struct tm * t;
    size_t len;
#ifdef _WIN32
    char aux[128];
    int pos = 0;
#endif

    if ( !buf || !size ) return 0;
    buf[0] = 0;                         /* empty string if strftime fails */
    if ( !format ) return 0;

#ifdef _WIN32
    /* adapt Linux formats to the Windows strftime, within aux[] */
    while ( *format && pos < 120 ) {
        if ( *format == '%' ) {
            aux[pos++] = *format++;
            switch ( *format ) {
                case 'e': aux[pos++] = '#'; aux[pos] = 'd'; break;
                case 'l': aux[pos++] = '#'; aux[pos] = 'I'; break;
                case 'k': aux[pos++] = '#'; aux[pos] = 'H'; break;
                case 'P': aux[pos] = 'p'; break;
                case 'C': aux[pos++] = '%'; aux[pos++] = *format; aux[pos++] = '%'; aux[pos] = 'Y'; break;
                case 'u': aux[pos++] = '%'; aux[pos++] = *format; aux[pos++] = '%'; aux[pos] = 'w'; break;
                case '%': aux[pos++] = '%'; aux[pos++] = '%'; aux[pos] = '%'; break;
                default:  aux[pos] = *format; break;
            }
        } else {
            aux[pos] = *format;
        }
        if ( !*format ) break;
        format++;
        pos++;
    }
    aux[pos] = 0;
    format = aux;
#endif

    if ( !( t = localtime( &tim ) ) ) return 0;
    len = strftime( buf, size, format, t );
    if ( !len ) {
        buf[0] = 0;
        return 0;
    }

#ifdef _WIN32
    {
        /* deshace las marcas %u y %C puestas arriba (compacta sobre el mismo buffer: nunca crece) */
        const char * r = buf;
        char * w = buf;
        while ( *r ) {
            if ( *r == '%' && r[1] ) {
                r++;
                if ( *r == 'u' && r[1] ) {
                    r++;
                    *w++ = ( *r == '0' ) ? '7' : *r;
                    r++;
                } else if ( *r == 'C' && r[1] && r[2] ) {
                    *w++ = r[1];
                    *w++ = r[2];
                    r += r[3] ? ( r[4] ? 5 : 4 ) : 3;
                } else {
                    *w++ = *r++;
                }
            } else {
                *w++ = *r++;
            }
        }
        *w = 0;
        len = ( size_t )( w - buf );
    }
#endif

    return len;
}
