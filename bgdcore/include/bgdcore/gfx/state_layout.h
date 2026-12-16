/*
 * Fuente UNICA de los globales de gfx (screen, frame_info, fade_info, wm_info, text, background, scroll[]).
 * Como render_layout.h, de cada tabla salen la struct de C (bgdcore/gfx/state.h y scroll.h) y el texto DCB que ve el
 * compilador en `globals_def` de libmod_gfx. Cada entrada es X((declaracion C entre parentesis), "texto DCB").
 * No incluye mas que render_layout.h (macros): lo pueden usar el compilador y los modulos.
 */
#ifndef BGDCORE_GFX_STATE_LAYOUT_H
#define BGDCORE_GFX_STATE_LAYOUT_H

#include <bgdcore/gfx/render_layout.h>

#define BGC_SCREEN_FIELDS(X) \
    X((int64_t fullscreen, scale_resolution, scale_resolution_aspectratio;), \
      "    INT fullscreen=0;\n" "    INT scale_resolution=-1;\n" "    INT scale_resolution_aspectratio=0;\n")

#define BGC_FRAME_INFO_FIELDS(X) \
    X((int64_t fps, speed_gauge; double frame_time; int64_t frames_count;), \
      "   INT fps;\n" "   INT speed_gauge=0;\n" "   DOUBLE frame_time=0;\n" "   INT frames_count=0;\n")

#define BGC_FADE_INFO_FIELDS(X) \
    X((int64_t fading;), "   INT fading;\n")

/* exit_status: SDL_QUIT; window_status: MINIMIZED 0, VISIBLE 1; focus_status; mouse_status: dentro de la ventana 1 */
#define BGC_WM_INFO_FIELDS(X) \
    X((int64_t exit_status, window_status, focus_status, mouse_status;), \
      "   INT exit_status=0;\n" "   INT window_status=1;\n" "   INT focus_status=1;\n" "   INT mouse_status=1;\n")

/* valores por defecto de los textos nuevos; los punteros se guardan como enteros de 64 bits */
#define BGC_TEXT_FIELDS(X) \
    X((int64_t region, z, flags;), "   INT region=-1;\n" "   INT z=-512;\n" "   INT flags;\n") \
    X((uint8_t alpha, color_r, color_g, color_b;), \
      "   BYTE alpha=255;\n" "   BYTE color_r=255;\n" "   BYTE color_g=255;\n" "   BYTE color_b=255;\n") \
    X((int64_t blendmode;), "   INT blendmode=" BGC_LAYOUT_STR(BGC_BLEND_DISABLED) ";\n") \
    X((bgc_custom_blendmode custom_blendmode;), "   G_CUSTOM_BLENDMODE custom_blendmode;\n") \
    X((int64_t shader, shader_params;), "   UINT * shader=NULL;\n" "   INT * shader_params=NULL;")

#define BGC_BACKGROUND_FIELDS(X) \
    X((int64_t file, graph;), "   INT file=0;\n" "   INT graph=0;\n") \
    X((uint8_t color_r, color_g, color_b;), "   BYTE color_r=255;\n" "   BYTE color_g=255;\n" "   BYTE color_b=255;\n") \
    X((int64_t flags, angle;), "   INT flags=0;\n" "   INT angle=0;\n") \
    X((double size, size_x, size_y;), "   DOUBLE size=100.0;\n" "   DOUBLE size_x=100.0;\n" "   DOUBLE size_y=100.0;\n") \
    X((int64_t blendmode;), "   INT blendmode=" BGC_LAYOUT_STR(BGC_BLEND_DISABLED) ";\n") \
    X((bgc_custom_blendmode custom_blendmode;), "   G_CUSTOM_BLENDMODE custom_blendmode;\n") \
    X((int64_t shader, shader_params;), "   UINT * shader=NULL;\n" "   INT * shader_params=NULL;")

/* un elemento de scroll[] (63 = 64 elementos: BGC_MAX_SCROLLS) */
#define BGC_SCROLL_FIELDS(X) \
    X((double x0, y0, x1, y1;), "   DOUBLE x0=0;\n" "   DOUBLE y0=0;\n" "   DOUBLE x1=0;\n" "   DOUBLE y1=0;\n") \
    X((int64_t z;), "   INT z=512;\n") \
    X((int64_t camera;), "   INT camera=0;\n") \
    X((double ratio, speed;), "   DOUBLE ratio=0;\n" "   DOUBLE speed=0;\n") \
    X((int64_t region1, region2;), "   INT region1=-1;\n" "   INT region2=-1;\n") \
    X((int64_t flags1, flags2;), "   INT flags1;\n" "   INT flags2;\n") \
    X((int64_t follows;), "   INT follow=-1;\n") \
    X((uint8_t alpha, color_r, color_g, color_b, alpha2, color_r2, color_g2, color_b2;), \
      "   BYTE alpha=255;\n" "   BYTE color_r=255;\n" "   BYTE color_g=255;\n" "   BYTE color_b=255;\n" \
      "   BYTE alpha2=255;\n" "   BYTE color_r2=255;\n" "   BYTE color_g2=255;\n" "   BYTE color_b2=255;\n") \
    X((int64_t blend_mode1;), "   INT blendmode1=" BGC_LAYOUT_STR(BGC_BLEND_DISABLED) ";\n") \
    X((bgc_custom_blendmode custom_blend_mode1;), "   G_CUSTOM_BLENDMODE custom_blendmode1;\n") \
    X((int64_t blend_mode2;), "   INT blendmode2=" BGC_LAYOUT_STR(BGC_BLEND_DISABLED) ";\n") \
    X((bgc_custom_blendmode custom_blend_mode2;), "   G_CUSTOM_BLENDMODE custom_blendmode2;\n") \
    X((int64_t shader1, shader_params1;), "   UINT * shader1=NULL;\n" "   INT * shader_params1=NULL;") \
    X((int64_t shader2, shader_params2;), "   UINT * shader2=NULL;\n" "   INT * shader_params2=NULL;")

/* la struct global `mouse` (antes en libbginput): x/y los enlaza libmod_gfx (globals_fixup); el resto es del programa (cursor del raton) */
#define BGC_MOUSE_FIELDS(X) \
    X((int64_t x, y;), "   INT x=99999, y=99999;\n") \
    X((int64_t z;), "   INT z=-512;\n") \
    X((int64_t file, graph, angle;), "   INT file;\n" "   INT graph;\n" "   INT angle;\n") \
    X((double size, size_x, size_y;), "   DOUBLE size=100.0;\n" "   DOUBLE size_x=100.0;\n" "   DOUBLE size_y=100.0;\n") \
    X((int64_t flags, region;), "   INT flags;\n" "   INT region;\n") \
    X((int64_t left, middle, right, x1, x2;), "   INT left, middle, right, x1, x2;\n") \
    X((int64_t wheelup, wheeldown;), "   INT wheelup, wheeldown;\n") \
    X((int64_t wheelright, wheelleft;), "   INT wheelright, wheelleft;\n") \
    X((struct { int64_t x, y, w, h; } clip;), "   G_RECT clip=0,0,0,0;\n") \
    X((struct { int64_t x, y; } center;), "   G_POINT center=POINT_UNDEFINED,POINT_UNDEFINED;\n") \
    X((uint8_t alpha, color_r, color_g, color_b;), "   BYTE alpha=255;\n" "   BYTE color_r=255;\n" "   BYTE color_g=255;\n" "   BYTE color_b=255;\n") \
    X((int64_t blendmode;), "   INT blendmode=" BGC_LAYOUT_STR(BGC_BLEND_DISABLED) ";\n") \
    X((bgc_custom_blendmode custom_blendmode;), "   G_CUSTOM_BLENDMODE custom_blendmode;\n") \
    X((int64_t shader, shader_params;), "   UINT * shader=NULL;\n" "   INT * shader_params=NULL;\n")

/* Texto DCB completo de estos globales (lo usa globals_def de libmod_gfx) */
#define BGC_GFX_GLOBALS_DCB_TEXT \
    "STRUCT screen\n"     BGC_SCREEN_FIELDS(BGC_LAYOUT_AS_DCB)     "END\n" \
    "STRUCT frame_info\n" BGC_FRAME_INFO_FIELDS(BGC_LAYOUT_AS_DCB) "END\n" \
    "STRUCT fade_info\n"  BGC_FADE_INFO_FIELDS(BGC_LAYOUT_AS_DCB)  "END\n" \
    "STRUCT wm_info\n"    BGC_WM_INFO_FIELDS(BGC_LAYOUT_AS_DCB)    "END\n" \
    "STRUCT text\n"       BGC_TEXT_FIELDS(BGC_LAYOUT_AS_DCB)       "END\n" \
    "STRUCT background\n" BGC_BACKGROUND_FIELDS(BGC_LAYOUT_AS_DCB) "END\n" \
    "STRUCT scroll[63]\n" BGC_SCROLL_FIELDS(BGC_LAYOUT_AS_DCB)     "END\n" \
    "STRUCT mouse\n"     BGC_MOUSE_FIELDS(BGC_LAYOUT_AS_DCB)      "END\n"

#endif
