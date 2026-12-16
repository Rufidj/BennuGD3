/* The functions of the vec2 module, in plain C (they do not depend on BennuGD): used by the module for bgd3i (libmod_vec2.c)
   and, compiled along with the program, by the C that `bgd3c -t c` generates (@source directive of the .bgdn). */
#ifndef VEC2_H
#define VEC2_H
#include <stdint.h>
double       vec2_dot( double ax, double ay, double bx, double by );
double       vec2_length( double x, double y );        /* from the external library mini */
int64_t      vec2_hash( const char * s );               /* from the external library mini */
const char * vec2_name( void );                         /* from the external library mini */
int64_t      vec2_calls( void );                        /* module state: how many times something has been called */
#endif
