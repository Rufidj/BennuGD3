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

#ifndef __TEXT_H
#define __TEXT_H

#include <bgdcore/export.h>
#include <bgdcore/instance.h>
#include <bgdcore/config.h>

BGC_BEGIN_DECLS

/* --------------------------------------------------------------------------- */

#ifndef __BGDC__
#include <bgdcore/gfx/bitmap.h>
#include <bgdcore/gfx/regions.h>
#include <bgdcore/gfx/font.h>
#endif

/* --------------------------------------------------------------------------- */

#define BGC_MAX_TEXTS           1024

// Tipos para bgc_gfx_text_new_var

#define BGC_TEXT_TEXT           1
#define BGC_TEXT_STRING         2
#define BGC_TEXT_INT            3
#define BGC_TEXT_QWORD          4
#define BGC_TEXT_INT32          5
#define BGC_TEXT_DWORD          6
#define BGC_TEXT_SHORT          7
#define BGC_TEXT_WORD           8
#define BGC_TEXT_SBYTE          9
#define BGC_TEXT_BYTE           10
#define BGC_TEXT_CHAR           11
#define BGC_TEXT_DOUBLE         12
#define BGC_TEXT_FLOAT          13
#define BGC_TEXT_POINTER        14
#define BGC_TEXT_CHARARRAY      15

/* Alineacion para textos */
#define BGC_ALIGN_TOP_LEFT      0
#define BGC_ALIGN_TOP           1
#define BGC_ALIGN_TOP_RIGHT     2
#define BGC_ALIGN_CENTER_LEFT   3
#define BGC_ALIGN_CENTER        4
#define BGC_ALIGN_CENTER_RIGHT  5
#define BGC_ALIGN_BOTTOM_LEFT   6
#define BGC_ALIGN_BOTTOM        7
#define BGC_ALIGN_BOTTOM_RIGHT  8

#define BGC_COLOR_BLACK     "\e[30m"
#define BGC_COLOR_MAROON    "\e[31m"
#define BGC_COLOR_GREEN     "\e[32m"
#define BGC_COLOR_OLIVE     "\e[33m"
#define BGC_COLOR_NAVY      "\e[34m"
#define BGC_COLOR_PURPLE    "\e[35m"
#define BGC_COLOR_TEAL      "\e[36m"
#define BGC_COLOR_SILVER    "\e[37m"
#define BGC_COLOR_GRAY      "\e[90m"
#define BGC_COLOR_RED       "\e[91m"
#define BGC_COLOR_LIME      "\e[92m"
#define BGC_COLOR_YELLOW    "\e[93m"
#define BGC_COLOR_BLUE      "\e[94m"
#define BGC_COLOR_MAGENTA   "\e[95m"
#define BGC_COLOR_AQUA      "\e[96m"
#define BGC_COLOR_WHITE     "\e[97m"

#ifndef __BGDC__

/* --------------------------------------------------------------------------- */

BGC_API int64_t bgc_gfx_text_new( int64_t fontid, int64_t x, int64_t y, int64_t centered, const char * text ) ;
BGC_API int64_t bgc_gfx_text_new2( int64_t fontid, int64_t x, int64_t y, int64_t z, int64_t centered, const char * text ) ;
BGC_API int64_t bgc_gfx_text_new_var( int64_t fontid, int64_t x, int64_t y, int64_t centered, const void * var, int64_t type ) ;
BGC_API int64_t bgc_gfx_text_new_var2( int64_t fontid, int64_t x, int64_t y, int64_t z, int64_t centered, const void * var, int64_t type ) ;
BGC_API void bgc_gfx_text_move( int64_t textid, int64_t x, int64_t y ) ;
BGC_API void bgc_gfx_text_move2( int64_t textid, int64_t x, int64_t y, int64_t z ) ;
BGC_API void bgc_gfx_text_destroy( int64_t textid ) ;
BGC_API int64_t bgc_gfx_text_margintop( int64_t fontid, const unsigned char * text ) ;
BGC_API int64_t bgc_gfx_text_width( int64_t fontid, const unsigned char * text ) ;
BGC_API int64_t bgc_gfx_text_height( int64_t fontid, const unsigned char * text ) ;
BGC_API int64_t bgc_gfx_text_put( bgc_graph * dest, void * ptext, bgc_region * region, int64_t fontid, int64_t x, int64_t y, const unsigned char * text ) ;
BGC_API bgc_graph * bgc_gfx_text_bitmap( int64_t fontid, const char * text, int64_t centered ) ;
BGC_API int64_t bgc_gfx_text_in_bitmap( bgc_graph * gr, int64_t fontid, int64_t x, int64_t y, const char * text, int64_t alignment );
BGC_API void bgc_gfx_text_setrgba( int64_t textid, uint8_t r, uint8_t g, uint8_t b, uint8_t a );
BGC_API int64_t bgc_gfx_text_getrgba( int64_t textid, uint8_t * r, uint8_t * g, uint8_t * b, uint8_t * a );
BGC_API void * bgc_gfx_text_alloc(void);
BGC_API void bgc_gfx_text_setrgba_ptext( void * t, uint8_t r, uint8_t g, uint8_t b, uint8_t a );
BGC_API int64_t bgc_gfx_text_getrgba_ptext( void * t, uint8_t * r, uint8_t * g, uint8_t * b, uint8_t * a );

/* --------------------------------------------------------------------------- */

#endif

BGC_END_DECLS

/* todos los textos */
#define BGC_ALL_TEXT  0

#endif
