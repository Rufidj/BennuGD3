/*
 * media_stub.c - API de media (bgdcore/gfx/media.h) sin reproduccion de video.
 *
 * Se compila en lugar de media.c / media_theora.c cuando BGDCORE_VIDEO=OFF o no se encuentran theora/vorbis/ogg
 * (p. ej. Nintendo Switch, donde libvorbis y la libvorbisidec de SDL2_mixer chocan al enlazar). Los programas que usan
 * MEDIA_LOAD siguen enlazando: la carga falla (devuelve 0) y el resto de las llamadas no hacen nada.
 */
#include <bgdcore/gfx.h>   /* incluye gfx/media.h con los tipos que necesita */

void bgc_gfx_media_init( void ) {}
void bgc_gfx_media_exit( void ) {}

bgc_media * bgc_gfx_media_load( const char * media, int64_t * graph_id, int timeout ) {
    ( void ) media; ( void ) graph_id; ( void ) timeout;
    return NULL;
}

void bgc_gfx_media_unload( bgc_media * mh ) { ( void ) mh; }
int  bgc_gfx_media_play( bgc_media * mh ) { ( void ) mh; return 0; }
void bgc_gfx_media_pause_action( bgc_media * mh, int do_pause ) { ( void ) mh; ( void ) do_pause; }
void bgc_gfx_media_pause( bgc_media * mh ) { ( void ) mh; }
void bgc_gfx_media_resume( bgc_media * mh ) { ( void ) mh; }
void bgc_gfx_media_stop( bgc_media * mh ) { ( void ) mh; }
int64_t bgc_gfx_media_get_time( bgc_media * mh ) { ( void ) mh; return 0; }
int64_t bgc_gfx_media_get_duration( bgc_media * mh ) { ( void ) mh; return 0; }
int  bgc_gfx_media_get_status( bgc_media * mh ) { ( void ) mh; return BGC_MEDIA_STATUS_ERROR; }
int  bgc_gfx_media_get_mute( bgc_media * mh ) { ( void ) mh; return 0; }
void bgc_gfx_media_set_mute( bgc_media * mh, int status ) { ( void ) mh; ( void ) status; }
int  bgc_gfx_media_get_volume( bgc_media * mh ) { ( void ) mh; return 0; }
int  bgc_gfx_media_set_volume( bgc_media * mh, int volume ) { ( void ) mh; ( void ) volume; return 0; }
