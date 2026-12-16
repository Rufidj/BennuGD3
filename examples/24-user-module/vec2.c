#include "vec2.h"
#include "mini.h"

static int64_t calls = 0;

double       vec2_dot( double ax, double ay, double bx, double by ) { calls++; return ax * bx + ay * by; }
double       vec2_length( double x, double y )                      { calls++; return mini_length( x, y ); }
int64_t      vec2_hash( const char * s )                            { calls++; return mini_hash( s ); }
const char * vec2_name( void )                                      { calls++; return mini_name(); }
int64_t      vec2_calls( void )                                     { return calls; }
