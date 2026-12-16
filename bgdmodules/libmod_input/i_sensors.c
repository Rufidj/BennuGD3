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

/* BGD3: los sensores son los de libbgdcore, que escribe directamente en el global sensors[] (mismo layout empaquetado). */

#include <SDL.h>

#include "bgddl.h"
#include "dlvaracc.h"

#include "libmod_input.h"

#include <bgdcore/input.h>

/* el global sensors[] declarado en libmod_input_exports.h: INT8 INT8 INT64 CHAR[64] FLOAT[6] */
BGC_STATIC_ASSERT( sizeof( bgc_sensor_data ) == 98, sensors_layout );
BGC_STATIC_ASSERT( MAX_SENSORS == BGC_MAX_SENSORS && MAX_SENSORS_VALUES == BGC_MAX_SENSOR_VALUES, sensors_count );

/* --------------------------------------------------------------------------- */

void process_sensors_events() {
    bgc_input_sensors_process();
}

/* --------------------------------------------------------------------------- */

void sensors_init() {
    bgc_input_bind_sensors( ( bgc_sensor_data * ) GLOADDR( libmod_input, SENSORS ) );
    bgc_input_sensors_init();
    SDL_Log( "SDL_NumSensors %d", SDL_NumSensors() );
}

/* --------------------------------------------------------------------------- */

void sensors_exit() {
    bgc_input_sensors_exit();
    bgc_input_bind_sensors( NULL );
}

/* --------------------------------------------------------------------------- */
