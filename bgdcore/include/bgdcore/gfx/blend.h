#ifndef __BENNUGD_BLEND_H__
#define __BENNUGD_BLEND_H__

#include <bgdcore/export.h>
#include <bgdcore/instance.h>
#include <bgdcore/config.h>
#ifdef BGC_GFX_SDL_GPU
#include <bgdcore/gfx/sdl_gpu_api.h>
#endif

BGC_BEGIN_DECLS

/* Las conversiones a los modos de mezcla del backend usan sus tipos: estan en <bgdcore/sdl_interop.h> */

BGC_END_DECLS

/* factores y ecuaciones de mezcla para bgc_custom_blendmode (valores de OpenGL) */
#ifdef BGC_GFX_SDL_GPU
#define BGC_GL_ZERO                      GPU_FUNC_ZERO
#define BGC_GL_ONE                       GPU_FUNC_ONE
#define BGC_GL_SRC_COLOR                 GPU_FUNC_SRC_COLOR
#define BGC_GL_ONE_MINUS_SRC_COLOR       GPU_FUNC_ONE_MINUS_SRC
#define BGC_GL_SRC_ALPHA                 GPU_FUNC_SRC_ALPHA
#define BGC_GL_ONE_MINUS_SRC_ALPHA       GPU_FUNC_ONE_MINUS_SRC_ALPHA
#define BGC_GL_DST_ALPHA                 GPU_FUNC_DST_ALPHA
#define BGC_GL_ONE_MINUS_DST_ALPHA       GPU_FUNC_ONE_MINUS_DST_ALPHA
#define BGC_GL_DST_COLOR                 GPU_FUNC_DST_COLOR
#define BGC_GL_ONE_MINUS_DST_COLOR       GPU_FUNC_ONE_MINUS_DST
#define BGC_GL_FUNC_ADD                  GPU_EQ_ADD
#define BGC_GL_FUNC_SUBTRACT             GPU_EQ_SUBTRACT
#define BGC_GL_FUNC_REVERSE_SUBTRACT     GPU_EQ_REVERSE_SUBTRACT
#else
#define BGC_GL_ZERO                      0
#define BGC_GL_ONE                       1
#define BGC_GL_SRC_COLOR                 0x0300
#define BGC_GL_ONE_MINUS_SRC_COLOR       0x0301
#define BGC_GL_SRC_ALPHA                 0x0302
#define BGC_GL_ONE_MINUS_SRC_ALPHA       0x0303
#define BGC_GL_DST_ALPHA                 0x0304
#define BGC_GL_ONE_MINUS_DST_ALPHA       0x0305
#define BGC_GL_DST_COLOR                 0x0306
#define BGC_GL_ONE_MINUS_DST_COLOR       0x0307
#define BGC_GL_FUNC_ADD                  0x8006
#define BGC_GL_FUNC_SUBTRACT             0x800A
#define BGC_GL_FUNC_REVERSE_SUBTRACT     0x800B
#endif
#define BGC_GL_SRC_ALPHA_SATURATE        0x0308
#define BGC_GL_CONSTANT_COLOR            0x8001
#define BGC_GL_ONE_MINUS_CONSTANT_COLOR  0x8002
#define BGC_GL_CONSTANT_ALPHA            0x8003
#define BGC_GL_ONE_MINUS_CONSTANT_ALPHA  0x8004
#define BGC_GL_MIN                       0x8007
#define BGC_GL_MAX                       0x8008

#endif /* __BENNUGD_BLEND_H__ */
