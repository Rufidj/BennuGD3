/* El codigo original de BGD2 ignora que el renderer software rechace las mezclas a medida; bgdcore usa entonces
   la estandar equivalente (bgc_gfx_blend_get_sdl2_fallback). Para comparar lo demas, al original se le hace lo mismo:
   sus llamadas a SDL_Set*BlendMode pasan por aqui (ver CMakeLists.txt). */
#include <SDL.h>
#include <bgdcore/gfx.h>
#include <bgdcore/sdl_interop.h>

static SDL_BlendMode sustituta( SDL_BlendMode m ) {
    if ( m == bgc_gfx_blend_get_sdl2_blend_mode( BGC_BLEND_ADD, NULL ) ) return bgc_gfx_blend_get_sdl2_fallback( BGC_BLEND_ADD );
    if ( m == bgc_gfx_blend_get_sdl2_blend_mode( BGC_BLEND_MULTIPLY, NULL ) ) return bgc_gfx_blend_get_sdl2_fallback( BGC_BLEND_MULTIPLY );
    return SDL_BLENDMODE_BLEND;
}

int bgc_test_orig_texture_blend( SDL_Texture * t, SDL_BlendMode m ) {
    int r = SDL_SetTextureBlendMode( t, m );
    return r ? SDL_SetTextureBlendMode( t, sustituta( m ) ) : r;
}

int bgc_test_orig_draw_blend( SDL_Renderer * rr, SDL_BlendMode m ) {
    int r = SDL_SetRenderDrawBlendMode( rr, m );
    return r ? SDL_SetRenderDrawBlendMode( rr, sustituta( m ) ) : r;
}
