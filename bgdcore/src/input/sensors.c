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

/*
 * libbgdcore - sensores (acelerometro, giroscopio...). Port de libbginput/i_sensors.c de BGD2.
 */
#include <string.h>
#include <bgdcore/unaligned.h>
#include <SDL.h>
#include <bgdcore/bgdcore.h>
#include "../internal.h"

static SDL_Sensor *sdl_sensors[BGC_MAX_SENSORS] = { 0 };
static bgc_sensor_data g_sensors_own[BGC_MAX_SENSORS];
bgc_sensor_data *bgc__sensors = g_sensors_own;
static int g_owns_sensor_subsystem = 0;

bgc_sensor_data *bgc_input_sensors(void) { return bgc__sensors; }
void bgc_input_bind_sensors(bgc_sensor_data *external) { bgc__sensors = external ? external : g_sensors_own; }

void bgc__sensors_process(void) {
    SDL_Event e;
    bgc_sensor_data *sensors = bgc__sensors;
    int i, j;

    while (SDL_PeepEvents(&e, 1, SDL_GETEVENT, SDL_SENSORUPDATE, SDL_SENSORUPDATE) > 0) {
        if (e.type == SDL_SENSORUPDATE) {
            SDL_SensorID id = e.sensor.which;
            for (i = 0; i < BGC_MAX_SENSORS; i++) {
                if (sensors[i].active && sensors[i].instance_id == id) {
                    for (j = 0; j < BGC_MAX_SENSOR_VALUES; j++) bgc_st_float((uint8_t *)sensors[i].values + j * sizeof(float), e.sensor.data[j]);
                    break;
                }
            }
        }
    }
}

void bgc__sensors_init(void) {
    bgc_sensor_data *sensors = bgc__sensors;
    int count, i;

    if (!SDL_WasInit(SDL_INIT_SENSOR)) {
        if (SDL_InitSubSystem(SDL_INIT_SENSOR) == 0) g_owns_sensor_subsystem = 1;
    }

    bgc_platform_enable_event_range(SDL_SENSORUPDATE, SDL_SENSORUPDATE);

    SDL_SetHint(SDL_HINT_ACCELEROMETER_AS_JOYSTICK, "0");
    SDL_SensorUpdate();

    count = SDL_NumSensors();
    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "bgdcore: SDL_NumSensors %d", count);
    for (i = 0; i < count && i < BGC_MAX_SENSORS; i++) {
        SDL_Sensor *s = SDL_SensorOpen(i);
        if (s) {
            bgc_sensor_data *sd = &sensors[i];
            const char *name = SDL_SensorGetName(s);
            sdl_sensors[i] = s;
            sd->active = 1;
            sd->type = (int8_t)SDL_SensorGetType(s);
            sd->instance_id = SDL_SensorGetInstanceID(s);
            if (name) { strncpy(sd->name, name, sizeof(sd->name) - 1); sd->name[sizeof(sd->name) - 1] = '\0'; }
            else sd->name[0] = '\0';
            SDL_SensorGetData(s, sd->values, BGC_MAX_SENSOR_VALUES);
        }
    }
}

void bgc__sensors_exit(void) {
    int i;
    for (i = 0; i < BGC_MAX_SENSORS; i++) {
        if (sdl_sensors[i]) { SDL_SensorClose(sdl_sensors[i]); sdl_sensors[i] = NULL; }
        bgc__sensors[i].active = 0;
    }
    if (g_owns_sensor_subsystem && SDL_WasInit(SDL_INIT_SENSOR)) SDL_QuitSubSystem(SDL_INIT_SENSOR);
    g_owns_sensor_subsystem = 0;
}
