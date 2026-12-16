/*
 *  Copyright (C) SplinterGU (Fenix/BennuGD) (Since 2006)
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
/* --------------------------------------------------------------------------- */

#ifndef __G_BASE_H
#define __G_BASE_H

#include <bgdcore/export.h>
#include <bgdcore/instance.h>
#include <bgdcore/config.h>

BGC_BEGIN_DECLS


#include <stdint.h>

/* --------------------------------------------------------------------------- */

/* Color interno BennuGD2: 0xRRGGBBAA */
#define BGC_BGDCOLOR_R(c) (((uint32_t)(c) >> 24) & 0xff)
#define BGC_BGDCOLOR_G(c) (((uint32_t)(c) >> 16) & 0xff)
#define BGC_BGDCOLOR_B(c) (((uint32_t)(c) >>  8) & 0xff)
#define BGC_BGDCOLOR_A(c) ( (uint32_t)(c)        & 0xff)

#define BGC_BGDCOLOR(r,g,b,a) \
    ((((uint32_t)(r)) << 24) | (((uint32_t)(g)) << 16) | \
     (((uint32_t)(b)) <<  8) |  ((uint32_t)(a)))

/* --------------------------------------------------------------------------- */

/* misma forma que los tipos de SDL / sdl-gpu (se comprueba en <bgdcore/sdl_interop.h>) */
#ifdef BGC_GFX_SDL_GPU
typedef struct { float x, y, w, h; } bgc_rect;      /* region de un grafico, en el formato del backend */
#else
typedef struct { int x, y, w, h; } bgc_rect;
#endif
typedef struct { int x, y; } bgc_point;
typedef struct { int x, y, w, h; } bgc_irect;
typedef struct { uint8_t r, g, b, a; } bgc_color;

typedef struct {
    double x;
    double y;
    double x2;
    double y2;
} bgc_box;

/* --------------------------------------------------------------------------- */

BGC_END_DECLS

#endif
