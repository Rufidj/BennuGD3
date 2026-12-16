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

/* --------------------------------------------------------------------------- */

#ifndef __FILE_DIV_H
#define __FILE_DIV_H

/* --------------------------------------------------------------------------- */

#ifndef __BGDC__

/* Los formatos DIV (MAP/FPG/FNT) los carga libbgdcore (bgdcore/src/gfx/file_div.c); aqui solo quedan los nombres de siempre. */
#include <bgdcore/gfx/file_div.h>

#define MAP_MAGIC BGC_MAP_MAGIC
#define M32_MAGIC BGC_M32_MAGIC
#define M16_MAGIC BGC_M16_MAGIC
#define M01_MAGIC BGC_M01_MAGIC
#define PAL_MAGIC BGC_PAL_MAGIC
#define FNT_MAGIC BGC_FNT_MAGIC
#define FNX_MAGIC BGC_FNX_MAGIC
#define FPG_MAGIC BGC_FPG_MAGIC
#define F32_MAGIC BGC_F32_MAGIC
#define F16_MAGIC BGC_F16_MAGIC
#define F01_MAGIC BGC_F01_MAGIC

#define gr_load_fpg  bgc_gfx_load_fpg
#define gr_font_load bgc_gfx_font_load_file
#define gr_load_map  bgc_gfx_load_map

/* --------------------------------------------------------------------------- */

#endif
#endif
