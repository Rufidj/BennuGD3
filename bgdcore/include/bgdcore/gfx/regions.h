/*
 *  Copyright (C) SplinterGU (Fenix/BennuGD) (Since 2006)
 *  Copyright (C) 2002-2006 Fenix Team (Fenix)
 *  Copyright (C) 1999-2002 José Luis Cebrián Pagüe (Fenix)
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

#ifndef __REGIONS_H
#define __REGIONS_H

#include <bgdcore/export.h>
#include <bgdcore/instance.h>
#include <bgdcore/config.h>

BGC_BEGIN_DECLS

/* --------------------------------------------------------------------------- */

#include <bgdcore/gfx/region.h>

/* --------------------------------------------------------------------------- */

#define BGC_MAX_REGIONS 256

/* --------------------------------------------------------------------------- */

BGC_API extern bgc_region bgc_gfx_regions[ BGC_MAX_REGIONS ];

/* --------------------------------------------------------------------------- */

BGC_API void bgc_gfx_region_define( int64_t region, int64_t x, int64_t y, int64_t width, int64_t height );
BGC_API void bgc_gfx_region_union( bgc_region * a, bgc_region * b );
BGC_API int bgc_gfx_region_is_empty( bgc_region * a );
BGC_API int bgc_gfx_region_is_out( bgc_region * a, bgc_region * b );
BGC_API bgc_region * bgc_gfx_region_new( int64_t x, int64_t y, int64_t width, int64_t height );
BGC_API void bgc_gfx_region_destroy( bgc_region * );
BGC_API bgc_region * bgc_gfx_region_get( int64_t n );

/* --------------------------------------------------------------------------- */

BGC_END_DECLS

#endif
