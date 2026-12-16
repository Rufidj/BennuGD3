/*
 *  Formatos de fichero de DIV/Fenix/BennuGD: MAP (m01/map/m16/m32), FPG (f01/fpg/f16/f32) y FNT/FNX.
 *  Los enteros en disco son SIEMPRE little-endian; el resultado de la carga no depende del endian del host.
 */
#ifndef BGC_GFX_FILE_DIV_H
#define BGC_GFX_FILE_DIV_H

#include <bgdcore/export.h>
#include <bgdcore/config.h>

BGC_BEGIN_DECLS

#define BGC_MAP_MAGIC "map\x1A\x0D\x0A\x00"
#define BGC_M32_MAGIC "m32\x1A\x0D\x0A\x00"
#define BGC_M16_MAGIC "m16\x1A\x0D\x0A\x00"
#define BGC_M01_MAGIC "m01\x1A\x0D\x0A\x00"
#define BGC_PAL_MAGIC "pal\x1A\x0D\x0A\x00"
#define BGC_FNT_MAGIC "fnt\x1A\x0D\x0A\x00"
#define BGC_FNX_MAGIC "fnx\x1A\x0D\x0A\x00"
#define BGC_FPG_MAGIC "fpg\x1A\x0D\x0A\x00"
#define BGC_F32_MAGIC "f32\x1A\x0D\x0A\x00"
#define BGC_F16_MAGIC "f16\x1A\x0D\x0A\x00"
#define BGC_F01_MAGIC "f01\x1A\x0D\x0A\x00"

/* Carga un FPG en una libreria nueva. Devuelve su id, o -1 si el fichero no existe o es invalido. */
BGC_API int64_t bgc_gfx_load_fpg( const char * libname );
/* Carga una fuente FNT/FNX. Devuelve el id de la fuente, o -1 si falla. */
BGC_API int64_t bgc_gfx_font_load_file( const char * filename );
/* Carga un MAP en la libreria del sistema (0) con un codigo nuevo. Devuelve el codigo, o 0 si falla. */
BGC_API int64_t bgc_gfx_load_map( const char * mapname );

BGC_END_DECLS

#endif
