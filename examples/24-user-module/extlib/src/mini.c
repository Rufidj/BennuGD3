#include <math.h>
#include "mini.h"
double mini_length( double x, double y ) { return sqrt( x * x + y * y ); }
int mini_hash( const char * s ) { unsigned h = 5381; while ( *s ) h = h * 33 + (unsigned char) *s++; return (int) ( h & 0x7fffffff ); }
const char * mini_name( void ) { return "mini 1.0 (external library)"; }
