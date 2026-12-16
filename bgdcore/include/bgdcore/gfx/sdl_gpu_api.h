/* SDL_gpu.h para las cabeceras publicas. Arrastra SDL.h, y la API no debe renombrar main (lo de Android e iOS lo hace bgdcore.h). */
#ifndef BGDCORE_GFX_SDL_GPU_API_H
#define BGDCORE_GFX_SDL_GPU_API_H

#ifndef SDL_MAIN_HANDLED
#define SDL_MAIN_HANDLED
#include <SDL_gpu.h>
#undef SDL_MAIN_HANDLED
#else
#include <SDL_gpu.h>
#endif

#endif
