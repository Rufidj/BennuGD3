/*
 * video_host.h - libmod_video (de BennuGD2) en BennuGD3: los nombres del 2D de BennuGD2 que usa el modulo, traducidos a la API
 * publica de libbgd3core. Con BGDN_NATIVE (bgd3c -t c) el mismo .c se compila contra libbgd3core solo (ver bgdmodules/bgd2x).
 * El video se pinta con SDL_gpu (GPU_UpdateImageBytes y shaders GLSL de YUV): hace falta el render OpenGL de BennuGD3
 * (VIDEO_RENDERER=opengl); con Vulkan el modulo usa la conversion por CPU si no puede crear el destino de GPU.
 */
#ifndef VIDEO_HOST_H
#define VIDEO_HOST_H

#include "bgd2x.h"
#ifndef BGDN_NATIVE
#include "dlvaracc.h"
#endif
#include <bgdcore/gfx.h>
#include <bgdcore/sdl_interop.h>

typedef bgc_graph  GRAPH;
typedef bgc_region REGION;

/* BennuGD3 deja el grafico en RAM y crea la textura en el primer uso (bgc_gfx_texture_sync); el video escribe directamente
   en la textura (graph->tex) desde que lo abre, asi que se crea ya (video_open va en el hilo principal). */
static inline bgc_graph * video_bitmap_new( int64_t code, int64_t w, int64_t h, SDL_Surface * s ) {
    bgc_graph * g = bgc_gfx_bitmap_new( code, w, h, s );
    if ( g ) bgc_gfx_texture_sync( g );
    return g;
}
#define bitmap_new          video_bitmap_new
#define bitmap_next_code    bgc_gfx_bitmap_next_code
#define grlib_add_map       bgc_gfx_grlib_add_map
#define grlib_unload_map    bgc_gfx_grlib_unload_map
#define gr_new_object       bgc_gfx_new_object
#define gr_destroy_object   bgc_gfx_destroy_object

#endif
