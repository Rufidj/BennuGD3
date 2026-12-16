/*
 *  Copyright (C) SplinterGU (Fenix/BennuGD) (Since 2006)
 *  Copyright (C) 2002-2006 Fenix Team (Fenix)
 *  Copyright (C) 1999-2002 José Luis Cebrián Pagüe (Fenix)
 *
 *  This bgc_file is part of Bennu Game Development
 *
 *  This software is provided 'as-is', without any express or implied
 *  warranty. In no event will the authors be held liable for any damages
 *  arising from the use of this software.
 *
 *  Permission is granted to anyone to use this software for any purpose,
 *  including commercial applications, and to alter it and redistribute it
 *  freely, subject to the following restrictions:
 *
 *     1. The origin of this software must not be misrepresented; you must not
 *     claim that you wrote the original software. If you use this software
 *     in a product, an acknowledgment in the product documentation would be
 *     appreciated but is not required.
 *
 *     2. Altered source versions must be plainly marked as such, and must not be
 *     misrepresented as being the original software.
 *
 *     3. This notice may not be removed or altered from any source
 *     distribution.
 *
 */

/* --------------------------------------------------------------------------- */

#include <bgdcore/gfx.h>
#include <bgdcore/file.h>
#include <bgdcore/endian.h>
#include "gfx_priv.h"
#include <stdlib.h>
#include <string.h>

/* --------------------------------------------------------------------------- */

/* Cabecera de cada grafico de un FPG (60 bytes, enteros little-endian en disco). Era una variable global en BGD2. */
typedef struct {
    int     code;
    int     regsize;
    char    name[32];
    char    fpname[12];
    int     width;
    int     height;
    int     flags;
} fpg_chunk;

/* --------------------------------------------------------------------------- */

typedef struct _chardata {
    int width;
    int height;
    int xadvance;
    int yadvance;
    int xoffset;
    int yoffset;
    int fileoffset;
} _chardata;

/* --------------------------------------------------------------------------- */
/* --------------------------------------------------------------------------- */
/* --------------------------------------------------------------------------- */

static char * gr_read_pal( bgc_file * fp ) {
    uint8_t * colors = malloc( 768 );
    int i;

    if ( !bgc_file_read( fp, colors, 768 ) ) return NULL;

    for ( i = 0; i < 768; i++ ) colors[i] <<= 2;

    return ( char * ) colors;
}

/* --------------------------------------------------------------------------- */

static char * gr_read_pal_with_gamma( bgc_file * fp ) {
    char * colors = gr_read_pal( fp );

    /* Skip gamma definition */
    if ( colors ) bgc_file_seek( fp, 576, SEEK_CUR );

    return colors;
}

/* --------------------------------------------------------------------------- */

/* Static convenience function */
static int64_t gr_read_lib( bgc_file * fp ) {
    char header[8];
    short int px, py;
    int bpp, ii;
    int64_t libid;
    uint32_t y;
    unsigned c;
    bgc_grlib * lib;
    char * colors = NULL;
    int st = 0;
    fpg_chunk chunk;

    libid = bgc_gfx_grlib_new();
    if ( libid < 0 ) return -1;

    lib = bgc_gfx_grlib_get( libid );
    if ( !lib ) {
        bgc_gfx_grlib_destroy( libid );
        return -1;
    }

    if ( bgc_file_read( fp, header, sizeof( header ) ) != sizeof( header ) ) {
        bgc_gfx_grlib_destroy( libid );
        return -1;
    }

    if ( strcmp( header, BGC_F32_MAGIC ) == 0 ) bpp = 32;
    else if ( strcmp( header, BGC_F16_MAGIC ) == 0 ) bpp = 16;
    else if ( strcmp( header, BGC_FPG_MAGIC ) == 0 ) bpp = 8;
    else if ( strcmp( header, BGC_F01_MAGIC ) == 0 ) bpp = 1;
    else {
        bgc_gfx_grlib_destroy( libid );
        return -1;
    }

    if ( bpp == 8 && !( colors = gr_read_pal_with_gamma( fp ) ) ) {
        bgc_gfx_grlib_destroy( libid );
        return -1;
    }

    SDL_Palette * pal = NULL;
    if ( colors ) {
        pal = SDL_AllocPalette( 256 );
        if ( !pal ) {
            bgc_gfx_grlib_destroy( libid );
            free( colors );
            return -1;
        }

        SDL_Color * cl = malloc( sizeof( SDL_Color ) * 256 );
        if ( !cl ) {
            SDL_FreePalette( pal );
            bgc_gfx_grlib_destroy( libid );
            free( colors );
            return -1;
        }

        int i;

        for ( i = 0; i < 256; i++ ) {
            cl[i].r = colors[i*3];
            cl[i].g = colors[i*3+1];
            cl[i].b = colors[i*3+2];
            cl[i].a = 255;
        }
        free( colors );
        SDL_SetPaletteColors( pal, (const SDL_Color *)cl, 0, 256 );
        free( cl );
    }

    uint32_t rmask, gmask, bmask, amask;
    bgc_gfx_getRGBA_mask( bpp, &rmask, &gmask, &bmask, &amask );

    while ( !bgc_file_eof( fp ) ) {
        if ( bgc_file_read( fp, &chunk, sizeof( chunk ) ) != sizeof( chunk ) ) break;

        BGC_ARRANGE_DWORD( &chunk.code );
        if ( chunk.code < 0 || chunk.code > 999 ) break;
        BGC_ARRANGE_DWORD( &chunk.regsize );
        BGC_ARRANGE_DWORD( &chunk.width );
        BGC_ARRANGE_DWORD( &chunk.height );
        BGC_ARRANGE_DWORD( &chunk.flags );

        /* Graph header */

        SDL_Surface* surface = SDL_CreateRGBSurface(0, chunk.width, chunk.height, bpp, rmask, gmask, bmask, amask );
        if ( !surface ) {
            if ( pal ) SDL_FreePalette( pal );
            bgc_gfx_grlib_destroy( libid );
            return -1;
        }

        if ( pal ) SDL_SetSurfacePalette( surface, pal );

        // Set transparent color
        if ( bpp != 32 ) {
            if ( bpp == 1 ) SDL_SetColorKey( surface, SDL_TRUE, 1 );
            else            SDL_SetColorKey( surface, SDL_TRUE, 0 );
        }

        int ncpoints = chunk.flags;
        bgc_cpoint * cpoints = NULL;

        if ( ncpoints ) {
            cpoints = ( bgc_cpoint * ) malloc( ncpoints * sizeof( bgc_cpoint ) );
            if ( !cpoints ) {
                SDL_FreeSurface( surface );
                if ( pal ) SDL_FreePalette( pal );
                bgc_gfx_grlib_destroy( libid );
                return -1;
            }

            for ( c = 0; c < ncpoints; c++ ) {
                if ( !bgc_file_readSint16( fp, &px ) || !bgc_file_readSint16( fp, &py ) ) {
                    free( cpoints );
                    SDL_FreeSurface( surface );
                    if ( pal ) SDL_FreePalette( pal );
                    bgc_gfx_grlib_destroy( libid );
                    return -1;
                }
                if ( px == -1 && py == -1 ) {
                    cpoints[c].x = BGC_CPOINT_UNDEFINED;
                    cpoints[c].y = BGC_CPOINT_UNDEFINED;
                } else {
                    cpoints[c].x = px;
                    cpoints[c].y = py;
                }
            }
        }

        /* Graphic data */

        int widthb = chunk.width * bpp / 8;
        if (( widthb * 8 / bpp ) < chunk.width ) widthb++;

        for ( y = 0; y < chunk.height; y++ ) {
            uint8_t * line = ( uint8_t * ) surface->pixels + surface->pitch * y;

            switch ( bpp ) {
                case    32:
                    st = bgc_file_readUint32A( fp, ( uint32_t * ) line, chunk.width );
                    break;

                case    16:
                    st = bgc_file_readUint16A( fp, ( uint16_t * ) line, chunk.width );
                    break;

                case    8:
                    st = bgc_file_read( fp, line, widthb );
                    break;

                case    1:
                    st = bgc_file_read( fp, line, widthb );
                    for ( ii = 0; ii < widthb; ii++ ) line[ii] = ~line[ii];
                    break;

            }

            if ( !st ) {
                free( cpoints );
                SDL_FreeSurface( surface );
                if ( pal ) SDL_FreePalette( pal );
                bgc_gfx_grlib_destroy( libid );
                return -1;
            }
        }

        bgc_graph *gr = bgc_gfx_bitmap_new( chunk.code, 0, 0, surface );
        if ( !gr ) {
            free( cpoints );
            SDL_FreeSurface( surface );
            if ( pal ) SDL_FreePalette( pal );
            bgc_gfx_grlib_destroy( libid );
            return -1;
        }
        SDL_FreeSurface( surface );

        memcpy( gr->name, chunk.name, sizeof( chunk.name ) );
        gr->name[31] = 0;
        gr->ncpoints = ncpoints;
        gr->cpoints = cpoints;

        bgc_gfx_grlib_add_map( libid, gr );
    }

    if ( pal ) SDL_FreePalette( pal );

    return libid;
}

/* --------------------------------------------------------------------------- */

static int64_t gr_font_loadfrom( bgc_file * fp ) {

    char header[ 8 ];
    int bpp;
    int types, i, ii;
    int64_t id;
    uint32_t y;
    bgc_font * f;
    char * colors = NULL;

    struct {
        int width;
        int height;
        int yoffset;
        int fileoffset;
    } oldchardata[ 256 ];

    _chardata chardata[ 256 ];

    /* Read the bgc_file header */

    if ( bgc_file_read( fp, header, sizeof( header ) ) != sizeof( header ) ) return -1;

    if ( memcmp( header, BGC_FNT_MAGIC, 7 ) != 0 &&
         memcmp( header, BGC_FNX_MAGIC, 7 ) != 0 ) {
        return -1;
    }

    bpp = header[ 7 ];
    if ( bpp == 0 ) bpp = 8;

    /* Read or ignore the palette */

    if ( bpp == 8 && !( colors = gr_read_pal_with_gamma( fp ) ) ) return -1;

    SDL_Palette * pal = NULL;
    if ( colors ) {
        pal = SDL_AllocPalette( 256 );
        if ( !pal ) {
            free( colors );
            return -1;
        }

        SDL_Color * cl = malloc( sizeof( SDL_Color ) * 256 );
        if ( !cl ) {
            SDL_FreePalette( pal );
            free( colors );
            return -1;
        }

        for ( i = 0; i < 256; i++ ) {
            cl[ i ].r = colors[ i * 3 + 0 ];
            cl[ i ].g = colors[ i * 3 + 1 ];
            cl[ i ].b = colors[ i * 3 + 2 ];
            cl[ i ].a = 255;
        }

        free( colors );
        colors = NULL;

        SDL_SetPaletteColors( pal, ( const SDL_Color * ) cl, 0, 256 );
        free( cl );
    }

    /* Read the character data (detect old format) */

    if ( header[ 2 ] == 'x' ) {
        if ( !bgc_file_readSint32( fp, &types ) ) {
            if ( pal ) SDL_FreePalette( pal );
            return -1;
        }

        if ( bgc_file_read( fp, chardata, sizeof( chardata ) ) != sizeof( chardata ) ) {
            if ( pal ) SDL_FreePalette( pal );
            return -1;
        }

        for ( i = 0; i < 256; i++ ) {
            BGC_ARRANGE_DWORD( &chardata[ i ].width );
            BGC_ARRANGE_DWORD( &chardata[ i ].height );
            BGC_ARRANGE_DWORD( &chardata[ i ].xadvance );
            BGC_ARRANGE_DWORD( &chardata[ i ].yadvance );
            BGC_ARRANGE_DWORD( &chardata[ i ].xoffset );
            BGC_ARRANGE_DWORD( &chardata[ i ].yoffset );
            BGC_ARRANGE_DWORD( &chardata[ i ].fileoffset );
        }
    } else {
        if ( !bgc_file_readSint32( fp, &types ) ) {
            if ( pal ) SDL_FreePalette( pal );
            return -1;
        }

        if ( bgc_file_read( fp, oldchardata, sizeof( oldchardata ) ) != sizeof( oldchardata ) ) {
            if ( pal ) SDL_FreePalette( pal );
            return -1;
        }

        for ( i = 0; i < 256; i++ ) {
            BGC_ARRANGE_DWORD( &oldchardata[ i ].width );
            BGC_ARRANGE_DWORD( &oldchardata[ i ].height );
            BGC_ARRANGE_DWORD( &oldchardata[ i ].yoffset );
            BGC_ARRANGE_DWORD( &oldchardata[ i ].fileoffset );

            chardata[ i ].width      = oldchardata[ i ].width;
            chardata[ i ].height     = oldchardata[ i ].height;
            chardata[ i ].xoffset    = 0;
            chardata[ i ].yoffset    = oldchardata[ i ].yoffset;
            chardata[ i ].xadvance   = oldchardata[ i ].width;
            chardata[ i ].yadvance   = oldchardata[ i ].height + oldchardata[ i ].yoffset;
            chardata[ i ].fileoffset = oldchardata[ i ].fileoffset;
        }
    }

    /* Create the font */

    if ( header[ 2 ] == 'x' )
        id = bgc_gfx_font_new( types );
    else
        id = bgc_gfx_font_new( BGC_CHARSET_CP850 );

    if ( id == -1 ) {
        if ( pal ) SDL_FreePalette( pal );
        return -1;
    }

    f = bgc_gfx_fonts[ id ];
    if ( !f ) {
        bgc_gfx_font_destroy( id );
        if ( pal ) SDL_FreePalette( pal );
        return -1;
    }

    uint32_t rmask = 0, gmask = 0, bmask = 0, amask = 0;
    int surface_bpp = bpp;

    /* A 1-bpp source glyph will be expanded to an 8-bpp indexed surface */

    if ( bpp == 1 ) {
        surface_bpp = 8;
    } else {
        bgc_gfx_getRGBA_mask( bpp, &rmask, &gmask, &bmask, &amask );
    }

    int min_xadvance = 0;

    /* Calculate the maximum packed row size */

    int max_widthb = 0;

    for ( i = 0; i < 256; i++ ) {
        int widthb;

        if ( bpp == 1 )
            widthb = ( chardata[ i ].width + 7 ) >> 3;
        else
            widthb = chardata[ i ].width * ( bpp >> 3 );

        if ( widthb > max_widthb )
            max_widthb = widthb;
    }

    /* One temporary buffer for every 1-bpp glyph row */

    uint8_t * packed = NULL;

    if ( bpp == 1 && max_widthb > 0 ) {
        packed = malloc( max_widthb );

        if ( !packed ) {
            bgc_gfx_font_destroy( id );
            if ( pal ) SDL_FreePalette( pal );
            return -1;
        }
    }

    /* Load the character bitmaps */

    for ( i = 0; i < 256; i++ ) {

        f->glyph[ i ].xadvance = chardata[ i ].xadvance;
        f->glyph[ i ].yadvance = chardata[ i ].yadvance;

        if ( !min_xadvance )
            min_xadvance = chardata[ i ].xadvance;
        else if ( chardata[ i ].xadvance > 0 && chardata[ i ].xadvance < min_xadvance )
            min_xadvance = chardata[ i ].xadvance;

        if ( chardata[ i ].fileoffset == 0 ||
             chardata[ i ].width == 0 ||
             chardata[ i ].height == 0 ) {
            continue;
        }

        f->glyph[ i ].xoffset = chardata[ i ].xoffset;
        f->glyph[ i ].yoffset = chardata[ i ].yoffset;

        bgc_file_seek( fp, chardata[ i ].fileoffset, SEEK_SET );

        SDL_Surface * surface = SDL_CreateRGBSurface(
            0,
            chardata[ i ].width,
            chardata[ i ].height,
            surface_bpp,
            rmask, gmask, bmask, amask
        );

        if ( !surface ) {
            if ( packed ) free( packed );
            bgc_gfx_font_destroy( id );
            if ( pal ) SDL_FreePalette( pal );
            return -1;
        }

        if ( bpp == 1 ) {

            /* Minimal palette for a monochrome glyph */

            SDL_Color font_palette[ 2 ] = {
                {   0,   0,   0, 255 }, /* index 0: transparent */
                { 255, 255, 255, 255 }  /* index 1: glyph */
            };

            SDL_Palette * font_pal = SDL_AllocPalette( 2 );

            if ( !font_pal ) {
                SDL_FreeSurface( surface );
                if ( packed ) free( packed );
                bgc_gfx_font_destroy( id );
                if ( pal ) SDL_FreePalette( pal );
                return -1;
            }

            if ( SDL_SetPaletteColors( font_pal, font_palette, 0, 2 ) < 0 ) {
                SDL_FreePalette( font_pal );
                SDL_FreeSurface( surface );
                if ( packed ) free( packed );
                bgc_gfx_font_destroy( id );
                if ( pal ) SDL_FreePalette( pal );
                return -1;
            }

            SDL_SetSurfacePalette( surface, font_pal );
            SDL_FreePalette( font_pal );

            /* Index 0 is the transparent background */

            SDL_SetColorKey( surface, SDL_TRUE, 0 );

        } else {

            if ( pal )
                SDL_SetSurfacePalette( surface, pal );

            if ( bpp != 32 )
                SDL_SetColorKey( surface, SDL_TRUE, 0 );
        }

        /* Packed row size in the source bgc_file */

        int widthb;

        if ( bpp == 1 )
            widthb = ( chardata[ i ].width + 7 ) >> 3;
        else
            widthb = chardata[ i ].width * ( bpp >> 3 );

        for ( y = 0; y < ( uint32_t ) chardata[ i ].height; y++ ) {

            uint8_t * line =
                ( uint8_t * ) surface->pixels + surface->pitch * y;

            int st = 0;

            switch ( bpp ) {

                case 32:
                    st = bgc_file_readUint32A(
                        fp,
                        ( uint32_t * ) line,
                        chardata[ i ].width
                    );
                    break;

                case 16:
                    st = bgc_file_readUint16A(
                        fp,
                        ( uint16_t * ) line,
                        chardata[ i ].width
                    );
                    break;

                case 8:
                    if ( ( st = bgc_file_read( fp, line, widthb ) ) != widthb )
                        st = 0;
                    break;

                case 1:
                    if ( ( st = bgc_file_read( fp, packed, widthb ) ) != widthb ) {
                        st = 0;
                    } else {
                        /* Expand 1 bpp to 8 bpp, MSB first */

                        for ( ii = 0; ii < chardata[ i ].width; ii++ ) {
                            int bit =
                                ( packed[ ii >> 3 ] >> ( 7 - ( ii & 7 ) ) ) & 1;

                            line[ ii ] = bit ? 1 : 0;
                        }

                        st = widthb;
                    }
                    break;
            }

            if ( !st ) {
                SDL_FreeSurface( surface );
                if ( packed ) free( packed );
                bgc_gfx_font_destroy( id );
                if ( pal ) SDL_FreePalette( pal );
                return -1;
            }
        }

        f->glyph[ i ].glymap = bgc_gfx_bitmap_new( i, 0, 0, surface );

        SDL_FreeSurface( surface );

        if ( !f->glyph[ i ].glymap ) {
            if ( packed ) free( packed );
            if ( pal ) SDL_FreePalette( pal );
            bgc_gfx_font_destroy( id );
            return -1;
        }

        bgc_gfx_bitmap_add_cpoint( f->glyph[ i ].glymap, 0, 0 );

        f->glyph[ i ].yoffset = chardata[ i ].yoffset;
    }

    if ( f->glyph[ 32 ].xadvance == 0 )
        f->glyph[ 32 ].xadvance = min_xadvance;

    if ( packed ) free( packed );
    if ( pal ) SDL_FreePalette( pal );

    return id;
}

/* --------------------------------------------------------------------------- */

static bgc_graph * gr_read_map( bgc_file * fp ) {
    char header[8], name[32];
    unsigned short int w, h, c;
    int height, width, ii;
    uint32_t y;
    int bpp, code;
    int st = 0;
    char * colors = NULL;

    /* Carga los datos de cabecera */
    if ( bgc_file_read( fp, header, sizeof( header ) ) != sizeof( header ) ) return NULL;

    if ( strcmp( header, BGC_M32_MAGIC ) == 0 ) bpp = 32;
    else if ( strcmp( header, BGC_M16_MAGIC ) == 0 ) bpp = 16;
    else if ( strcmp( header, BGC_MAP_MAGIC ) == 0 ) bpp = 8;
    else if ( strcmp( header, BGC_M01_MAGIC ) == 0 ) bpp = 1;
    else return NULL;

    if ( !bgc_file_readUint16( fp, &w ) || !bgc_file_readUint16( fp, &h ) || !bgc_file_readSint32( fp, &code ) ) return NULL;   /* BGD2: valores sin inicializar */

    height = h;
    width = w;

    if ( bgc_file_read( fp, name, sizeof( name ) ) != sizeof( name ) ) return NULL;
    name[31] = 0;

    if ( bpp == 8 && !( colors = gr_read_pal_with_gamma( fp ) ) ) return NULL;

    SDL_Palette * pal = NULL;
    if ( colors ) {
        pal = SDL_AllocPalette( 256 );
        if ( !pal ) {
            free( colors );
            return NULL;
        }

        SDL_Color * cl = malloc( sizeof( SDL_Color ) * 256 );
        if ( !cl ) {
            SDL_FreePalette( pal );
            free( colors );
            return NULL;
        }

        int i;

        for ( i = 0; i < 256; i++ ) {
            cl[i].r = colors[i*3];
            cl[i].g = colors[i*3+1];
            cl[i].b = colors[i*3+2];
            cl[i].a = 255;
        }
        free( colors );
        SDL_SetPaletteColors( pal, (const SDL_Color *)cl, 0, 256 );
        free( cl );
    }

    /* Control points */

    if ( !bgc_file_readUint16( fp, &c ) ) {
        if ( pal ) SDL_FreePalette( pal );
        return NULL;
    }
    int ncpoints = c;
    bgc_cpoint * cpoints = NULL;

    if ( ncpoints ) {
        cpoints = ( bgc_cpoint * ) malloc( ncpoints * sizeof( bgc_cpoint ) );
        if ( !cpoints ) {
            if ( pal ) SDL_FreePalette( pal );
            return NULL;
        }

        for ( c = 0; c < ncpoints; c++ ) {
            if ( !bgc_file_readUint16( fp, &w ) || !bgc_file_readUint16( fp, &h ) ) {
                free( cpoints );
                if ( pal ) SDL_FreePalette( pal );
                return NULL;
            }
            if (( short int ) w == -1 && ( short int ) h == -1 ) {
                w = BGC_CPOINT_UNDEFINED;
                h = BGC_CPOINT_UNDEFINED;
            }
            cpoints[c].x = w;
            cpoints[c].y = h;
        }
    }

    /* Graph header */

    uint32_t rmask, gmask, bmask, amask;
    bgc_gfx_getRGBA_mask( bpp, &rmask, &gmask, &bmask, &amask );

    SDL_Surface* surface = SDL_CreateRGBSurface(0, width, height, bpp, rmask, gmask, bmask, amask );
    if ( !surface ) {
        if ( pal ) SDL_FreePalette( pal );
        free( cpoints );
        return NULL;
    }

    if ( pal ) SDL_SetSurfacePalette( surface, pal );

    // Set transparent color
    if ( bpp != 32 ) {
        if ( bpp == 1 ) SDL_SetColorKey( surface, SDL_TRUE, 1 );
        else            SDL_SetColorKey( surface, SDL_TRUE, 0 );
    }

    /* Graphic data */

    int widthb = width * bpp / 8;
    if (( widthb * 8 / bpp ) < width ) widthb++;

    for ( y = 0; y < height; y++ ) {
        uint8_t * line = ( uint8_t * ) surface->pixels + surface->pitch * y;

        switch ( bpp ) {
            case    32:
                st = bgc_file_readUint32A( fp, ( uint32_t * ) line, width );
                break;

            case    16:
                st = bgc_file_readUint16A( fp, ( uint16_t * ) line, width );
                break;

            case    8:
                if ( ( st = bgc_file_read( fp, line, widthb ) ) != widthb ) st = 0;
                break;

            case    1:
                if ( ( st = bgc_file_read( fp, line, widthb ) ) != widthb ) st = 0;
                else
                    for ( ii = 0; ii < widthb; ii++ ) line[ii] = ~line[ii];
                break;

        }

        if ( !st ) {
            SDL_FreeSurface( surface );
            if ( pal ) SDL_FreePalette( pal );
            free( cpoints );
            return 0;
        }
    }

    bgc_graph *gr = bgc_gfx_bitmap_new( code, 0, 0, surface );
    SDL_FreeSurface( surface );
    if ( pal ) SDL_FreePalette( pal );          /* the surface keeps its own reference */
    if ( !gr ) {
        free( cpoints );
        return 0;
    }

    strcpy( gr->name, name );
    gr->ncpoints = ncpoints;
    gr->cpoints = cpoints;

    return gr;
}

/* --------------------------------------------------------------------------- */
/* Publics                                                                     */
/* --------------------------------------------------------------------------- */

int64_t bgc_gfx_load_map( const char * mapname ) {
    bgc_graph * gr;
    bgc_file * fp = bgc_file_open( mapname, "rb" );
    if ( !fp ) return 0;

    gr = gr_read_map( fp );
    bgc_file_close( fp );

    if ( !gr ) return 0;

    // Don't matter the bgc_file code, we must force a new code...
    gr->code = bgc_gfx_bitmap_next_code();

    bgc_gfx_grlib_add_map( 0, gr );
    return gr->code;
}

/* --------------------------------------------------------------------------- */
/*
 *  FUNCTION : bgc_gfx_font_load_file
 *
 *  Load a font from a given bgc_file, in FNT (DIV) format
 *
 *  PARAMS :
 *  filename  Name of the bgc_file
 *
 *  RETURN VALUE :
 *      ID of the new font, or -1 if error
 *
 */

int64_t bgc_gfx_font_load_file( const char * filename ) {
    bgc_file * fp;
    int64_t result;
    if ( !filename ) return -1;
    fp = bgc_file_open( filename, "rb" );
    if ( !fp ) return -1;
    result = gr_font_loadfrom( fp );
    bgc_file_close( fp );
    return result;
}

/* --------------------------------------------------------------------------- */

/* --------------------------------------------------------------------------- */
/*
 *  FUNCTION : bgc_gfx_load_fpg
 *
 *  Load a FPG bgc_file
 *
 *  PARAMS :
 *  libname   Name of the bgc_file
 *
 *  RETURN VALUE :
 *      Internal ID of the library or -1 if invalid bgc_file
 *
 */

int64_t bgc_gfx_load_fpg( const char * libname ) {
    int libid;
    bgc_file * fp = bgc_file_open( libname, "rb" );
    if ( !fp ) return -1;
    libid = gr_read_lib( fp );
    bgc_file_close( fp );
    return libid;
}

/* --------------------------------------------------------------------------- */
