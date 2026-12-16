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

#ifndef __G_INSTANCE_H
#define __G_INSTANCE_H

#include <bgdcore/export.h>
#include <bgdcore/instance.h>
#include <bgdcore/config.h>

BGC_BEGIN_DECLS

#include <bgdcore/gfx/bitmap.h>
#include <bgdcore/gfx/regions.h>

/* --------------------------------------------------------------------------- */

BGC_API void bgc_gfx_instance_get_bbox( bgc_instance * i, bgc_graph * gr, bgc_region * dest );
BGC_API void bgc_gfx_draw_instance_at( bgc_instance * i, bgc_region * r, double x, double y, bgc_graph * dest ) ;
BGC_API void bgc_gfx_draw_instance( void * what, bgc_region * clip ) ;
BGC_API bgc_graph * bgc_gfx_instance_graph( bgc_instance * i ) ;
BGC_API int bgc_gfx_draw_instance_info( void * what, bgc_region * region, int64_t * z, int64_t * drawme );

/* --------------------------------------------------------------------------- */

/* ctype de un objeto: 0 = pantalla; los modulos pueden registrar un hook por ctype que actualiza su propio estado cuando el
   objeto se dibuja (NO debe dibujar). */
#define BGC_C_SCREEN 0
typedef void ( *bgc_instance_ctype_hook )( bgc_instance * i );
BGC_API void bgc_gfx_register_instance_ctype_hook( int64_t ctype, bgc_instance_ctype_hook hook );

BGC_END_DECLS

#endif
