/*
 * libbgdcore - graficos (2D). Port de libbggfx de BGD2. Necesita SDL2 y un backend de render:
 *   BGC_GFX_SDL_GPU       sdl-gpu (OpenGL / GLES)         <- el de BGD2 por defecto
 *   BGC_GFX_SDL_RENDERER  SDL_Renderer (tambien software, sirve para probar sin GPU)
 * (uno solo, elegido al compilar: ver bgdcore/config.h).
 *
 * Los nombres siguen la regla del port: funciones y globales bgc_gfx_*, tipos bgc_*, macros BGC_*.
 * Incluir SIEMPRE este fichero, no las cabeceras de gfx/ sueltas (dependen del orden).
 */
#ifndef BGDCORE_GFX_H
#define BGDCORE_GFX_H

#include <bgdcore/config.h>

#ifdef BGC_WITH_GFX

#include <bgdcore/gfx/bitwise_map.h>
#include <bgdcore/gfx/resolution.h>
#include <bgdcore/gfx/base.h>
#include <bgdcore/gfx/bitmap.h>
#include <bgdcore/gfx/blit.h>
#include <bgdcore/gfx/grlib.h>
#include <bgdcore/gfx/shaders.h>
#include <bgdcore/gfx/instance.h>
#include <bgdcore/gfx/object.h>
#include <bgdcore/gfx/video.h>
#include <bgdcore/gfx/regions.h>
#include <bgdcore/gfx/frame.h>
#include <bgdcore/gfx/wm.h>
#include <bgdcore/gfx/window.h>
#include <bgdcore/gfx/font.h>
#include <bgdcore/gfx/text.h>
#include <bgdcore/gfx/clear.h>
#include <bgdcore/gfx/pixel.h>
#include <bgdcore/gfx/fade.h>
#include <bgdcore/gfx/scroll.h>
#include <bgdcore/gfx/draw.h>
#include <bgdcore/gfx/screen.h>
#include <bgdcore/gfx/pathfind.h>
#include <bgdcore/gfx/file_div.h>
#include <bgdcore/gfx/collision.h>
#include <bgdcore/gfx/drawobj.h>
#include <bgdcore/gfx/map.h>
#include <bgdcore/gfx/glyph.h>
#include <bgdcore/gfx/cursor.h>
#include <bgdcore/gfx/media.h>   /* la API existe siempre; sin video (BGDCORE_VIDEO=OFF) la implementa src/gfx/media_stub.c */
#include <bgdcore/gfx/mathobj.h>
#include <bgdcore/gfx/blend.h>
#include <bgdcore/gfx/state.h>
#include <bgdcore/gfx/state_access.h>

#endif /* BGC_WITH_GFX */

#endif
