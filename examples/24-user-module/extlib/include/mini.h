/* mini: sample third party library. Nothing from BennuGD here: plain C. */
#ifndef MINI_H
#define MINI_H
double mini_length( double x, double y );     /* uses libm */
int    mini_hash( const char * s );
const char * mini_name( void );
#endif
