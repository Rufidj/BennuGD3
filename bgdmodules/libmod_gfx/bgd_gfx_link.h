/*
 * Enlace del interprete con el motor grafico de libbgdcore: las cabeceras del core y los tres puentes de
 * INSTANCE * (el proceso del interprete) a la instancia del planificador (bgc_instance *).
 */
#ifndef BGD_GFX_LINK_H
#define BGD_GFX_LINK_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <SDL.h>

#include <bgdcore/bgdcore.h>
#include <bgdcore/gfx.h>
#include <bgdcore/sdl_interop.h>

#include "bgdcore.h"
#include "bgddl.h"
#include "instance.h"
#include "bgd_dispatch.h"

#define C_SCREEN            0

#define instance_graph( i )                 bgc_gfx_instance_graph( BGD_INSTANCE( i ) )
#define instance_get_bbox( i, g, d )        bgc_gfx_instance_get_bbox( BGD_INSTANCE( i ), g, d )
#define draw_instance_at( i, r, x, y, d )   bgc_gfx_draw_instance_at( BGD_INSTANCE( i ), r, x, y, d )

#endif
