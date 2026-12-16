/*
 *  Cursor del raton (mouse.graph y compania de BGD2). Se dibuja cada frame, ordenado por z, en la posicion del raton del
 *  input (o en *x,*y si se indican). Solo se ve si graph > 0 y existe. Requiere gfx inicializado.
 */
#ifndef BGC_GFX_CURSOR_H
#define BGC_GFX_CURSOR_H

#include <stdint.h>
#include <bgdcore/export.h>
#include <bgdcore/gfx/blit.h>
#include <bgdcore/gfx/shaders.h>

BGC_BEGIN_DECLS

typedef struct bgc_cursor {
    int64_t file, graph;
    int64_t z;                              /* -512 */
    int64_t angle, flags, region;
    double  size, size_x, size_y;           /* % ; si size_x y size_y son 100 se usa size */
    struct { int64_t x, y, w, h; } clip;    /* w o h 0 = sin recorte */
    struct { int64_t x, y; } center;        /* BGC_POINT_UNDEFINED = centro del grafico */
    uint8_t alpha, color_r, color_g, color_b;
    int64_t blendmode;
    bgc_custom_blendmode custom_blendmode;
    bgc_shader            *shader;
    bgc_shader_parameters *shader_params;
    const int64_t *x, *y;                   /* NULL = bgc_input_get_state()->mouse */
} bgc_cursor;

BGC_API extern bgc_cursor bgc_gfx_cursor;

BGC_API void bgc_gfx_cursor_reset( void );  /* valores por defecto */
/* Registra el objeto que dibuja el cursor (con bgc_set_auto_hooks(1) ya lo hace bgc_gfx_init). Idempotente. Reinicia bgc_gfx_cursor. */
BGC_API void bgc_gfx_cursor_register( void );

BGC_END_DECLS

#endif
