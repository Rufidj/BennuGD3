/*
 * libbgdcore - "resolution" de un objeto: divisor (resolution > 0) o multiplicador (< 0) de sus coordenadas.
 * (RESOLXY/RESOLXYZ de libbggfx de BGD2; ahora reciben el objeto, no el modulo.)
 */
#ifndef BGDCORE_GFX_RESOLUTION_H
#define BGDCORE_GFX_RESOLUTION_H

#define BGC_RESOLXY(obj, x, y)                                                  \
    {                                                                           \
        int64_t res_ = ((bgc_render *)(obj)->render)->resolution;               \
        if ( res_ > 0 ) { ( x ) /= res_; ( y ) /= res_; }                       \
        else if ( res_ < 0 ) { ( x ) *= -res_; ( y ) *= -res_; }                \
    }

#define BGC_RESOLXYZ(obj, x, y, z)                                              \
    {                                                                           \
        int64_t res_ = ((bgc_render *)(obj)->render)->resolution;               \
        if ( res_ > 0 ) { ( x ) /= res_; ( y ) /= res_; ( z ) /= res_; }        \
        else if ( res_ < 0 ) { ( x ) *= -res_; ( y ) *= -res_; ( z ) *= -res_; }\
    }

#endif
