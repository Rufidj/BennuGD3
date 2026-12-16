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

#ifndef __OBJECT_H
#define __OBJECT_H

#include <bgdcore/export.h>
#include <bgdcore/instance.h>
#include <bgdcore/config.h>

BGC_BEGIN_DECLS

/* --------------------------------------------------------------------------- */

typedef int ( bgc_obj_info )( void * what, bgc_region * clip, int64_t * key, int64_t * ready );
typedef void ( bgc_obj_draw )( void * what, bgc_region * clip );

typedef struct _object {
    int64_t z;
    bgc_obj_info * info;
    bgc_obj_draw * draw;
    void * what;
    int64_t ready;         /* Ready to draw */
    int64_t seq;

    struct _object * prev;
    struct _object * next;
} bgc_render_object;

typedef struct _container {
    int64_t key;
    bgc_render_object * first_in_key;

    struct _container * prev;
    struct _container * next;
} bgc_render_container;

/* --------------------------------------------------------------------------- */

//extern bgc_render_container * bgc_gfx_sorted_object_list;

/* --------------------------------------------------------------------------- */

BGC_API bgc_render_container * bgc_gfx_search_container( int64_t key );
BGC_API bgc_render_container * bgc_gfx_get_container( int64_t key );
BGC_API void bgc_gfx_destroy_container( bgc_render_container * ctr );
BGC_API int64_t bgc_gfx_new_object( int64_t z, bgc_obj_info * info, bgc_obj_draw * draw, void * what );
BGC_API void bgc_gfx_destroy_object( int64_t id );
BGC_API void bgc_gfx_update_objects( void );
BGC_API void bgc_gfx_draw_objects( void );

/* --------------------------------------------------------------------------- */

BGC_END_DECLS

#endif
