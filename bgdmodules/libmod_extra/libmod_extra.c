/*
 * libmod_extra - funciones que BennuGD2 tiene y BennuGD3 todavia no, fuera de red y video:
 *   TTF_LOAD / TTF_SET_SIZE   fuentes TrueType (FreeType) como fuentes normales de BennuGD3
 *   SYSTEM_KEYBOARD_*         teclado del sistema; en PC no hay (devuelve -100 y el juego usa el suyo)
 *   PCM_*                     sonido generado por el programa (cola de SDL con dispositivo propio)
 *   BGD_SHOT=N                capturas de pantalla cada N fotogramas (para probar un juego sin tocarlo)
 *
 * TTF: BennuGD3 dibuja el texto byte a byte con 256 glifos (ISO-8859-1 / CP850; BGC_CHARSET_UTF8 esta declarado pero no
 * implementado en su core). Los glifos 0..255 son los de Latin-1. Para que los textos en UTF-8 de los .prg se lean, se
 * aproximan las secuencias de 2 bytes C3 xx (a con tilde, enye, dieresis...): el byte C3 no ocupa sitio y los bytes 80..BF
 * llevan la letra U+00C0..U+00FF. Las de C2 (abrir exclamacion/interrogacion, ordinales) no se pueden distinguir sin el
 * core: salen con la letra de C3. Con UTF-8 en el core de BennuGD3 esto sobraria.
 *
 * En C nativo (bgd3c -t c) se hace bien: el enlazado desvia las funciones de texto del core (--wrap, ver @bgdn mas abajo) y
 * aqui se convierten las cadenas de UTF-8 a Latin-1 antes de darselas; las fuentes TTF llevan entonces los 256 glifos de
 * Latin-1 tal cual (antes, en Karts: "7º" salia "7ú" y cada "¡" una "á"). Lo que no esta en Latin-1 se aproxima (... - " ' * >).
 * Una cadena que no es UTF-8 valido se deja como esta (ya venia en Latin-1).
 * write_var de una cadena: el core la relee en cada dibujo; el texto apunta a una copia convertida que se rehace (en el gancho
 * de cada fotograma) cuando la cadena del juego cambia.
 *   @bgdn @ldflags -Wl,--wrap=bgc_gfx_text_new -Wl,--wrap=bgc_gfx_text_new2 -Wl,--wrap=bgc_gfx_text_new_var -Wl,--wrap=bgc_gfx_text_new_var2 -Wl,--wrap=bgc_gfx_text_width -Wl,--wrap=bgc_gfx_text_height -Wl,--wrap=bgc_gfx_text_destroy
 * En consolas todo se enlaza junto: compilar con -DBGD_TEXT_WRAP_STATIC (llama a __real_*, que da el enlazador).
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
#ifdef BGDN_NATIVE
static int        g_utf8 = 0;            /* nativo: las cadenas llegan ya en Latin-1 (ver la cabecera) */
#else
static int        g_utf8 = 1;
#endif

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

#ifdef BGDN_NATIVE
/* UTF-8 -> Latin-1 para el core (dibuja un byte = un glifo). Devuelve 'in' si no hace falta tocarla, o 'buf'. */
static const char * a_latin1( const char * in, char * buf, size_t cap ) {
    const unsigned char * p = ( const unsigned char * ) in;
    int alto = 0;
    if ( !in ) return in;
    for ( const unsigned char * q = p; *q; q++ ) if ( *q >= 0x80 ) { alto = 1; break; }
    if ( !alto ) return in;
    size_t o = 0;
    while ( *p && o + 4 < cap ) {
        uint32_t c = *p; int n = 0;
        if ( c < 0x80 ) n = 0;
        else if ( ( c & 0xE0 ) == 0xC0 ) { c &= 0x1F; n = 1; }
        else if ( ( c & 0xF0 ) == 0xE0 ) { c &= 0x0F; n = 2; }
        else if ( ( c & 0xF8 ) == 0xF0 ) { c &= 0x07; n = 3; }
        else return in;                                       /* no es UTF-8: ya venia en Latin-1 */
        p++;
        for ( int k = 0; k < n; k++, p++ ) { if ( ( *p & 0xC0 ) != 0x80 ) return in; c = ( c << 6 ) | ( *p & 0x3F ); }
        const char * r = NULL;
        if ( c < 0x100 ) { buf[ o++ ] = ( char ) c; continue; }
        switch ( c ) {
            case 0x2026: r = "..."; break;
            case 0x2013: case 0x2014: case 0x2212: r = "-"; break;
            case 0x2018: case 0x2019: case 0x201A: r = "'"; break;
            case 0x201C: case 0x201D: case 0x201E: r = "\""; break;
            case 0x2022: case 0x2219: r = "\xB7"; break;
            case 0x2192: case 0x25B6: case 0x25BA: r = ">"; break;
            case 0x2190: case 0x25C0: case 0x25C4: r = "<"; break;
            case 0x2191: case 0x25B2: r = "^"; break;
            case 0x2193: case 0x25BC: r = "v"; break;
            case 0x2605: case 0x2606: case 0x2731: r = "*"; break;
            case 0x2713: case 0x2714: r = "v"; break;
            case 0x2717: case 0x2718: r = "x"; break;
            case 0x20AC: r = "E"; break;
            case 0x2122: r = "TM"; break;
            case 0xFEFF: case 0x200B: r = ""; break;          /* BOM / espacio de ancho cero */
            default: r = "?"; break;
        }
        while ( *r && o + 1 < cap ) buf[ o++ ] = *r++;
    }
    buf[ o ] = 0;
    return buf;
}
#ifdef BGD_TEXT_WRAP_STATIC
#define REAL( f ) __real_##f
int64_t __real_bgc_gfx_text_new( int64_t, int64_t, int64_t, int64_t, const char * );
int64_t __real_bgc_gfx_text_new2( int64_t, int64_t, int64_t, int64_t, int64_t, const char * );
int64_t __real_bgc_gfx_text_new_var( int64_t, int64_t, int64_t, int64_t, const void *, int64_t );
int64_t __real_bgc_gfx_text_new_var2( int64_t, int64_t, int64_t, int64_t, int64_t, const void *, int64_t );
void __real_bgc_gfx_text_destroy( int64_t );
int64_t __real_bgc_gfx_text_width( int64_t, const unsigned char * );
int64_t __real_bgc_gfx_text_height( int64_t, const unsigned char * );
#else
#define REAL( f ) f
#endif
int64_t __wrap_bgc_gfx_text_new( int64_t fontid, int64_t x, int64_t y, int64_t align, const char * text ) {
    char b[ 2048 ];
    return REAL( bgc_gfx_text_new )( fontid, x, y, align, a_latin1( text, b, sizeof b ) );
}
int64_t __wrap_bgc_gfx_text_new2( int64_t fontid, int64_t x, int64_t y, int64_t z, int64_t align, const char * text ) {
    char b[ 2048 ];
    return REAL( bgc_gfx_text_new2 )( fontid, x, y, z, align, a_latin1( text, b, sizeof b ) );
}

/* write_var de cadenas: copias convertidas */
#define SOMBRAS 128
static struct { int64_t id; const int64_t * src; int64_t val; char * antes; } g_sombra[ SOMBRAS ];
static void sombra_rehacer( int k ) {
    const char * t = ( const char * ) string_get( *g_sombra[ k ].src );
    if ( !t ) t = "";
    if ( g_sombra[ k ].antes && !strcmp( g_sombra[ k ].antes, t ) ) return;
    free( g_sombra[ k ].antes ); g_sombra[ k ].antes = strdup( t );
    char b[ 2048 ];
    int64_t nuevo = string_new( a_latin1( t, b, sizeof b ) );
    string_use( nuevo );
    if ( g_sombra[ k ].val ) string_discard( g_sombra[ k ].val );
    g_sombra[ k ].val = nuevo;
}
static void sombra_quitar( int k ) {
    if ( g_sombra[ k ].val ) string_discard( g_sombra[ k ].val );
    free( g_sombra[ k ].antes );
    memset( &g_sombra[ k ], 0, sizeof g_sombra[ k ] );
}
static void sombras_fotograma( void ) {
    for ( int k = 0; k < SOMBRAS; k++ ) if ( g_sombra[ k ].id ) sombra_rehacer( k );
}
static int64_t texto_var( int con_z, int64_t fontid, int64_t x, int64_t y, int64_t z, int64_t align, const void * var, int64_t type ) {
    int k = -1;
    if ( type == 2 /* BGC_TEXT_STRING */ && var ) for ( int i = 0; i < SOMBRAS; i++ ) if ( !g_sombra[ i ].id ) { k = i; break; }
    if ( k < 0 ) return con_z ? REAL( bgc_gfx_text_new_var2 )( fontid, x, y, z, align, var, type ) : REAL( bgc_gfx_text_new_var )( fontid, x, y, align, var, type );
    g_sombra[ k ].src = ( const int64_t * ) var;
    sombra_rehacer( k );
    int64_t id = con_z ? REAL( bgc_gfx_text_new_var2 )( fontid, x, y, z, align, &g_sombra[ k ].val, type ) : REAL( bgc_gfx_text_new_var )( fontid, x, y, align, &g_sombra[ k ].val, type );
    if ( id > 0 ) g_sombra[ k ].id = id; else sombra_quitar( k );
    return id;
}
int64_t __wrap_bgc_gfx_text_new_var( int64_t fontid, int64_t x, int64_t y, int64_t align, const void * var, int64_t type ) {
    return texto_var( 0, fontid, x, y, 0, align, var, type );
}
int64_t __wrap_bgc_gfx_text_new_var2( int64_t fontid, int64_t x, int64_t y, int64_t z, int64_t align, const void * var, int64_t type ) {
    return texto_var( 1, fontid, x, y, z, align, var, type );
}
void __wrap_bgc_gfx_text_destroy( int64_t id ) {
    REAL( bgc_gfx_text_destroy )( id );
    for ( int k = 0; k < SOMBRAS; k++ ) if ( g_sombra[ k ].id && ( !id || g_sombra[ k ].id == id ) ) sombra_quitar( k );
}
int64_t __wrap_bgc_gfx_text_width( int64_t fontid, const unsigned char * text ) {
    char b[ 2048 ];
    return REAL( bgc_gfx_text_width )( fontid, ( const unsigned char * ) a_latin1( ( const char * ) text, b, sizeof b ) );
}
int64_t __wrap_bgc_gfx_text_height( int64_t fontid, const unsigned char * text ) {
    char b[ 2048 ];
    return REAL( bgc_gfx_text_height )( fontid, ( const unsigned char * ) a_latin1( ( const char * ) text, b, sizeof b ) );
}
#endif

static int64_t libmod_extra_ttf_load( INSTANCE * my, int64_t * params ) {
    const char * fn = ( const char * ) string_get( params[ 0 ] );
    int64_t id = -1;
    /* SDL_RWops: also reads from the APK on Android (stdio cannot) */
    SDL_RWops * fp = fn && *fn ? SDL_RWFromFile( fn, "rb" ) : NULL;
    string_discard( params[ 0 ] );
    if ( !fp ) return -1;
    long len = ( long ) SDL_RWsize( fp );
    void * data = len > 0 ? malloc( ( size_t ) len ) : NULL;
    if ( !data || SDL_RWread( fp, data, 1, ( size_t ) len ) != ( size_t ) len ) { SDL_RWclose( fp ); free( data ); return -1; }
    SDL_RWclose( fp );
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
/* PCM: sonido generado por el programa (sintetizadores, trackers, emuladores). Cada PCM_OPEN abre un dispositivo de     */
/* audio propio con la cola de SDL (SDL_QueueAudio): no usa SDL_mixer, asi que MUSIC_PLAY y SOUND_PLAY siguen sonando.   */
/* Muestras de 16 bits con signo, intercaladas si hay 2 canales.                                                         */

#define PCM_MAX 8
static SDL_AudioDeviceID g_pcm[ PCM_MAX ];

static int pcm_slot( int64_t h ) { return ( h >= 1 && h <= PCM_MAX && g_pcm[ h - 1 ] ) ? ( int ) h - 1 : -1; }

/* PCM_OPEN(frecuencia, canales): devuelve un identificador (1..8) o 0 si no se pudo abrir */
static int64_t libmod_extra_pcm_open( INSTANCE * my, int64_t * params ) {
    int64_t rate = params[ 0 ], ch = params[ 1 ];
    int i;
    if ( rate < 8000 || rate > 192000 || ch < 1 || ch > 2 ) return 0;
    for ( i = 0; i < PCM_MAX && g_pcm[ i ]; i++ ) ;
    if ( i == PCM_MAX ) return 0;
    if ( !SDL_WasInit( SDL_INIT_AUDIO ) && SDL_InitSubSystem( SDL_INIT_AUDIO ) < 0 ) {
        fprintf( stderr, "PCM_OPEN: %s\n", SDL_GetError() );
        return 0;
    }
    SDL_AudioSpec want, have;
    SDL_zero( want );
    want.freq = ( int ) rate; want.format = AUDIO_S16SYS; want.channels = ( Uint8 ) ch;
    want.samples = 512;                               /* poca latencia: el programa mantiene la cola llena */
    SDL_AudioDeviceID d = SDL_OpenAudioDevice( NULL, 0, &want, &have, 0 );   /* sin cambios: SDL convierte si hace falta */
    if ( !d ) { fprintf( stderr, "PCM_OPEN: %s\n", SDL_GetError() ); return 0; }
    SDL_PauseAudioDevice( d, 0 );
    g_pcm[ i ] = d;
    return i + 1;
}

/* PCM_PUSH(id, puntero, bytes): anade muestras a la cola; 1 si ha ido bien */
static int64_t libmod_extra_pcm_push( INSTANCE * my, int64_t * params ) {
    int s = pcm_slot( params[ 0 ] );
    void * data = ( void * )( intptr_t ) params[ 1 ];
    int64_t n = params[ 2 ];
    if ( s < 0 || !data || n <= 0 ) return 0;
    return SDL_QueueAudio( g_pcm[ s ], data, ( Uint32 ) n ) == 0;
}

/* PCM_QUEUED(id): bytes que aun esperan en la cola (para no quedarse corto ni acumular retraso) */
static int64_t libmod_extra_pcm_queued( INSTANCE * my, int64_t * params ) {
    int s = pcm_slot( params[ 0 ] );
    return s < 0 ? 0 : ( int64_t ) SDL_GetQueuedAudioSize( g_pcm[ s ] );
}

/* PCM_CLEAR(id): vacia la cola (al pausar o cambiar de pista) */
static int64_t libmod_extra_pcm_clear( INSTANCE * my, int64_t * params ) {
    int s = pcm_slot( params[ 0 ] );
    if ( s < 0 ) return 0;
    SDL_ClearQueuedAudio( g_pcm[ s ] );
    return 1;
}

/* PCM_PAUSE(id, 1/0) */
static int64_t libmod_extra_pcm_pause( INSTANCE * my, int64_t * params ) {
    int s = pcm_slot( params[ 0 ] );
    if ( s < 0 ) return 0;
    SDL_PauseAudioDevice( g_pcm[ s ], params[ 1 ] ? 1 : 0 );
    return 1;
}

/* PCM_CLOSE(id) */
static int64_t libmod_extra_pcm_close( INSTANCE * my, int64_t * params ) {
    int s = pcm_slot( params[ 0 ] );
    if ( s < 0 ) return 0;
    SDL_CloseAudioDevice( g_pcm[ s ] );
    g_pcm[ s ] = 0;
    return 1;
}

/* ------------------------------------------------------------------------------------------------------------------ */
/* BGD_SHOT=N (como en BennuGD2): cada N fotogramas guarda la pantalla en $BGD_SHOT_DIR/shot_K.png (K = 1, 2...).      */

void libmod_extra_shot_frame( void ) {
    static int every = -1, frame = 0, k = 0;
#ifdef BGDN_NATIVE
    sombras_fotograma();
#endif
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
    for ( int i = 0; i < PCM_MAX; i++ ) if ( g_pcm[ i ] ) { SDL_CloseAudioDevice( g_pcm[ i ] ); g_pcm[ i ] = 0; }
}

#ifndef BGDN_NATIVE
#include "libmod_extra_exports.h"
#endif
