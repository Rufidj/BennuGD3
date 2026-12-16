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

/* BGD3: el tactil es el de libbgdcore. El core escribe directamente en el global touches[] (mismo layout empaquetado);
 * como en BGD2, solo actua en Android y si hay dispositivos tactiles (modo AUTO). */

#include <stddef.h>
#include <SDL.h>

#include "bgddl.h"
#include "dlvaracc.h"

#include "bgd_gfx_link.h"
#include "libmod_input.h"

#include <bgdcore/input.h>

/* el global touches[] declarado en libmod_input_exports.h: BOOL(1) INT64 INT64 FLOAT FLOAT FLOAT */
BGC_STATIC_ASSERT( sizeof( bgc_touch_point ) == 29, touches_layout );
BGC_STATIC_ASSERT( MAX_TOUCHES == BGC_MAX_TOUCHES, touches_count );

/* --------------------------------------------------------------------------- */

void process_touch_events() {
    bgc_input_set_view( bgc_gfx_renderer_width, bgc_gfx_renderer_height, bgc_gfx_renderer_offset_x, bgc_gfx_renderer_offset_y,
                        bgc_gfx_renderer_scale_factor_width, bgc_gfx_renderer_scale_factor_height );
    bgc_input_touch_process();
}

/* --------------------------------------------------------------------------- */

void touch_init() {
    bgc_input_bind_touches( ( bgc_touch_point * ) GLOADDR( libmod_input, TOUCHES ) );
    bgc_input_touch_init();
}

/* --------------------------------------------------------------------------- */
