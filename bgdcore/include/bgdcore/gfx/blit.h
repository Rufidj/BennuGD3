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

#ifndef __G_BLIT_H
#define __G_BLIT_H

#include <bgdcore/export.h>
#include <bgdcore/instance.h>
#include <bgdcore/config.h>

BGC_BEGIN_DECLS

#include <bgdcore/gfx/bitmap.h>
#include <bgdcore/gfx/regions.h>

/* --------------------------------------------------------------------------- */
/* Flags for bgc_gfx_blit                                                           */

#define BGC_B_HMIRROR                   0x0001
#define BGC_B_VMIRROR                   0x0002
#define BGC_B_TRANSLUCENT               0x0004
#define BGC_B_ABLEND                    0x0010
#define BGC_B_SBLEND                    0x0020
#define BGC_B_NOCOLORKEY                0x0080

/* Blend Modes */

#define BGC_BLEND_CUSTOM                -2
#define BGC_BLEND_DISABLED              -1
#define BGC_BLEND_NONE                  0
#define BGC_BLEND_NORMAL                1
#define BGC_BLEND_PREMULTIPLIED_ALPHA   2
#define BGC_BLEND_MULTIPLY              3
#define BGC_BLEND_ADD                   4
#define BGC_BLEND_SUBTRACT              5
#define BGC_BLEND_MOD_ALPHA             6
#define BGC_BLEND_SET_ALPHA             7
#define BGC_BLEND_SET                   8
#define BGC_BLEND_NORMAL_KEEP_ALPHA     9
#define BGC_BLEND_NORMAL_ADD_ALPHA      10
#define BGC_BLEND_NORMAL_FACTOR_ALPHA   11
#define BGC_BLEND_ALPHA_MASK            12

/* --------------------------------------------------------------------------- */

typedef int64_t bgc_blendmode;

#ifdef BGC_GFX_SDL_GPU

#endif

#ifdef _MSC_VER
#pragma pack(push, 1)
#endif

#ifdef __GNUC__
#define __PACKED __attribute__ ((packed))
#pragma pack(1)
#else
#define __PACKED
#define inline __inline
#endif

typedef struct {
    int64_t src_rgb;
    int64_t dst_rgb;
    int64_t src_alpha;
    int64_t dst_alpha;
    int64_t eq_rgb;
    int64_t eq_alpha;
} __PACKED bgc_custom_blendmode;

#ifdef __GNUC__
#pragma pack()
#endif

#ifdef _MSC_VER
#pragma pack(pop)
#endif

BGC_API int bgc_gfx_create_image_for_graph( bgc_graph * gr );

BGC_API int bgc_gfx_prepare_renderer( bgc_graph * dest,
                     bgc_region * clip,
                     int64_t flags,
                     bgc_blendmode * blend_mode );

BGC_API void bgc_gfx_blit( bgc_graph * dest, bgc_region * clip, double scrx, double scry, int64_t flags, int64_t angle, double scalex, double scaley, double centerx, double centery, bgc_graph * gr, bgc_rect * gr_clip, uint8_t alpha, uint8_t color_r, uint8_t color_g, uint8_t color_b, bgc_blendmode blend_mode, bgc_custom_blendmode * custom_blendmode );
BGC_API void bgc_gfx_get_bbox( bgc_region * dest, bgc_region * clip, double x, double y, int64_t flags, int64_t angle, double scalex, double scaley, double centerx, double centery, bgc_graph * gr, bgc_rect * map_clip );

/* Deja la textura lista para usarla, desde el hilo principal. SDL_gpu: un grafico recien cargado vive en RAM (surface, sin
   textura) y aqui se sube. SDL_Renderer: sube los cambios hechos en RAM. */
BGC_API void bgc_gfx_texture_sync( bgc_graph * gr );

/* --------------------------------------------------------------------------- */

BGC_END_DECLS

#endif
