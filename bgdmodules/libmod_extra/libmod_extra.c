/*
 * libmod_extra - funciones que BennuGD2 tiene y BennuGD3 todavia no, fuera de red y video:
 *   TTF_LOAD / TTF_SET_SIZE   fuentes TrueType (FreeType) como fuentes normales de BennuGD3
 *   SYSTEM_KEYBOARD_*         teclado del sistema; en PC no hay (devuelve -100 y el juego usa el suyo)
 *   BGD_SHOT=N                capturas de pantalla cada N fotogramas (para probar un juego sin tocarlo)
 *
 * TTF: BennuGD3 dibuja el texto byte a byte con 256 glifos (ISO-8859-1 / CP850; BGC_CHARSET_UTF8 esta declarado pero no
 * implementado en su core). Los glifos 0..255 son los de Latin-1. Para que los textos en UTF-8 de los .prg se lean, se
 * aproximan las secuencias de 2 bytes C3 xx (a con tilde, enye, dieresis...): el byte C3 no ocupa sitio y los bytes 80..BF
 * llevan la letra U+00C0..U+00FF. Las de C2 (abrir exclamacion/interrogacion, ordinales) no se pueden distinguir sin el
 * core: salen con la letra de C3. Con UTF-8 en el core de BennuGD3 esto sobraria.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bgd2x.h"
#include <bgdcore/gfx.h>
#include <bgdcore/sdl_interop.h>
#include <SDL.h>
#include <ft2build.h>
#include FT_FREETYPE_H

BGD_ABI_EXPORT_EXACT     /* escribe en bgc_font (estructura del core): se recompila con cada version de BennuGD3 */

/* ------------------------------------------------------------------------------------------------------------------ */
/* TTF                                                                                                                */

#define TTF_DEFAULT_PX  20
#define TTF_MAX_PX      4096

static FT_Library g_ft = NULL;
static FT_Face    g_face[ BGC_MAX_FONTS ];
static int64_t    g_px[ BGC_MAX_FONTS ];
static void *     g_data[ BGC_MAX_FONTS ];
static int        g_utf8 = 1;

static int64_t r26( FT_Pos v ) { return ( int64_t )( ( v + 32 ) >> 6 ); }

static bgc_graph * glyph_graph( int64_t code, const FT_Bitmap * b ) {
    uint32_t rm, gm, bm, am;
    if ( !b->width || !b->rows ) return NULL;
    bgc_gfx_getRGBA_mask( 32, &rm, &gm, &bm, &am );
    SDL_Surface * s = SDL_CreateRGBSurface( 0, ( int ) b->width, ( int ) b->rows, 32, rm, gm, bm, am );
    if ( !s ) return NULL;
    for ( unsigned y = 0; y < b->rows; y++ ) {
        uint32_t * d = ( uint32_t * )( ( uint8_t * ) s->pixels + ( size_t ) y * s->pitch );
        const uint8_t * src = b->buffer + ( ptrdiff_t ) y * b->pitch;
        for ( unsigned x = 0; x < b->width; x++ ) {
            uint8_t a = b->pixel_mode == FT_PIXEL_MODE_MONO ? ( ( src[ x >> 3 ] >> ( 7 - ( x & 7 ) ) ) & 1 ) * 255 : src[ x ];
            d[ x ] = SDL_MapRGBA( s->format, 255, 255, 255, a );
        }
    }
    SDL_SetSurfaceBlendMode( s, SDL_BLENDMODE_BLEND );
    bgc_graph * g = bgc_gfx_bitmap_new( code, 0, 0, s );
    SDL_FreeSurface( s );
    if ( g ) bgc_gfx_bitmap_add_cpoint( g, 0, 0 );
    return g;
}

/* que letra lleva el glifo n (ver la cabecera: aproximacion de UTF-8 de 2 bytes) */
static uint32_t glyph_codepoint( int n ) {
    if ( !g_utf8 ) return ( uint32_t ) n;
    if ( n >= 0x80 && n <= 0xBF ) return ( uint32_t )( 0xC0 + ( n - 0x80 ) );
    if ( n == 0xC2 || n == 0xC3 ) return 0;            /* prefijo: no ocupa */
    return ( uint32_t ) n;
}

static int render_glyphs( int64_t id ) {
    bgc_font * f = bgc_gfx_font_get( id );
    FT_Face face = g_face[ id ];
    if ( !f || !face || FT_Set_Pixel_Sizes( face, 0, ( FT_UInt ) g_px[ id ] ) ) return -1;
    int64_t asc = r26( face->size->metrics.ascender ), lh = r26( face->size->metrics.height ), mw = 0;
    if ( lh < 1 ) lh = asc - r26( face->size->metrics.descender );
    if ( lh < 1 ) lh = g_px[ id ];
    for ( int n = 0; n < BGC_MAX_GLYPH; n++ ) {
        if ( f->glyph[ n ].glymap ) { bgc_gfx_bitmap_destroy( f->glyph[ n ].glymap ); f->glyph[ n ].glymap = NULL; }
        f->glyph[ n ].xoffset = f->glyph[ n ].yoffset = f->glyph[ n ].xadvance = f->glyph[ n ].yadvance = 0;
        uint32_t cp = glyph_codepoint( n );
        if ( !cp && n ) continue;
        FT_UInt gi = FT_Get_Char_Index( face, cp );
        if ( FT_Load_Glyph( face, gi, FT_LOAD_DEFAULT ) || FT_Render_Glyph( face->glyph, FT_RENDER_MODE_LIGHT ) ) continue;
        FT_GlyphSlot sl = face->glyph;
        f->glyph[ n ].glymap   = glyph_graph( n, &sl->bitmap );
        f->glyph[ n ].xoffset  = sl->bitmap_left;
        f->glyph[ n ].yoffset  = asc - sl->bitmap_top;
        f->glyph[ n ].xadvance = r26( sl->advance.x ) > 0 ? r26( sl->advance.x ) : 0;
        f->glyph[ n ].yadvance = r26( sl->advance.y );
        if ( mw < f->glyph[ n ].xadvance ) mw = f->glyph[ n ].xadvance;
    }
    f->maxheight = lh;
    f->maxwidth = mw;
    return 0;
}

static int64_t libmod_extra_ttf_load( INSTANCE * my, int64_t * params ) {
    const char * fn = ( const char * ) string_get( params[ 0 ] );
    int64_t id = -1;
    FILE * fp = fn && *fn ? fopen( fn, "rb" ) : NULL;
    string_discard( params[ 0 ] );
    if ( !fp ) return -1;
    fseek( fp, 0, SEEK_END ); long len = ftell( fp ); fseek( fp, 0, SEEK_SET );
    void * data = len > 0 ? malloc( ( size_t ) len ) : NULL;
    if ( !data || fread( data, 1, ( size_t ) len, fp ) != ( size_t ) len ) { fclose( fp ); free( data ); return -1; }
    fclose( fp );
    if ( !g_ft && FT_Init_FreeType( &g_ft ) ) { free( data ); return -1; }
    FT_Face face;
    if ( FT_New_Memory_Face( g_ft, data, len, 0, &face ) ) { free( data ); return -1; }
    if ( ( id = bgc_gfx_font_new( BGC_CHARSET_ISO8859 ) ) < 0 ) { FT_Done_Face( face ); free( data ); return -1; }
    g_face[ id ] = face; g_data[ id ] = data; g_px[ id ] = TTF_DEFAULT_PX;
    if ( render_glyphs( id ) ) { bgc_gfx_font_destroy( id ); FT_Done_Face( face ); free( data ); g_face[ id ] = NULL; g_data[ id ] = NULL; return -1; }
    return id;
}

static int64_t libmod_extra_ttf_set_size( INSTANCE * my, int64_t * params ) {
    int64_t id = params[ 0 ], px = params[ 1 ];
    if ( id < 0 || id >= BGC_MAX_FONTS || !g_face[ id ] || !bgc_gfx_font_get( id ) ) return -1;
    if ( px < 1 || px > TTF_MAX_PX ) return -1;
    if ( g_px[ id ] == px ) return 0;
    int64_t old = g_px[ id ];
    g_px[ id ] = px;
    if ( render_glyphs( id ) ) { g_px[ id ] = old; render_glyphs( id ); return -1; }
    return 0;
}

/* ------------------------------------------------------------------------------------------------------------------ */
/* Teclado del sistema: en PC no hay. MP_FAKE_SYSKB="texto" lo simula para probar un programa (como en BennuGD2).        */

static int g_fake = 0, g_fake_polls = 0;
static char g_fake_text[ 256 ];

static int64_t libmod_extra_syskb_open( INSTANCE * my, int64_t * params ) {
    const char * e = getenv( "MP_FAKE_SYSKB" );
    string_discard( params[ 0 ] ); string_discard( params[ 1 ] );
    if ( !e ) return -100;
    snprintf( g_fake_text, sizeof g_fake_text, "%s", e );
    g_fake = 1; g_fake_polls = 0;
    return 0;
}
static int64_t libmod_extra_syskb_status( INSTANCE * my, int64_t * params ) { if ( !g_fake ) return 0; return ++g_fake_polls < 30 ? 1 : 2; }
static int64_t libmod_extra_syskb_ok( INSTANCE * my, int64_t * params ) { return g_fake && g_fake_polls >= 30 && strcmp( g_fake_text, "<cancel>" ) != 0; }
static int64_t libmod_extra_syskb_text( INSTANCE * my, int64_t * params ) {
    int64_t s = string_new( g_fake ? g_fake_text : "" );
    string_use( s );
    return s;
}
static int64_t libmod_extra_syskb_close( INSTANCE * my, int64_t * params ) { g_fake = 0; return 0; }

/* ------------------------------------------------------------------------------------------------------------------ */
/* BGD_SHOT=N (como en BennuGD2): cada N fotogramas guarda la pantalla en $BGD_SHOT_DIR/shot_K.png (K = 1, 2...).      */

void libmod_extra_shot_frame( void ) {
    static int every = -1, frame = 0, k = 0;
    if ( every < 0 ) { const char * e = getenv( "BGD_SHOT" ); every = e ? atoi( e ) : 0; }
    if ( every <= 0 || ++frame % every ) return;
    bgc_graph * g = bgc_gfx_g_get_screen();
    if ( !g ) return;
    const char * d = getenv( "BGD_SHOT_DIR" );
    char f[ 1024 ]; snprintf( f, sizeof f, "%s/shot_%d.png", d ? d : ".", ++k );
    bgc_gfx_map_save( g, f );
    bgc_gfx_grlib_unload_map( 0, g->code );
}

void __bgdexport( libmod_extra, module_initialize )( void ) {
    const char * e = getenv( "BGD_TTF_UTF8" );         /* 0 = glifos Latin-1 puros (textos en ISO-8859-1) */
    if ( e ) g_utf8 = atoi( e ) != 0;
}

void __bgdexport( libmod_extra, module_finalize )( void ) {
    for ( int i = 0; i < BGC_MAX_FONTS; i++ ) if ( g_face[ i ] ) { FT_Done_Face( g_face[ i ] ); free( g_data[ i ] ); g_face[ i ] = NULL; g_data[ i ] = NULL; }
    if ( g_ft ) { FT_Done_FreeType( g_ft ); g_ft = NULL; }
}

#ifndef BGDN_NATIVE
#include "libmod_extra_exports.h"
#endif
