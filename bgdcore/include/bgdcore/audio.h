/*
 * libbgdcore - audio: musica y efectos sobre SDL2_mixer. Port de libbgsound de BGD2.
 * Necesita SDL2_mixer (BGC_WITH_AUDIO).
 *
 * Los "ids" de musica y sonido son int64_t opacos (en la practica punteros, como en BGD2, porque los scripts los guardan
 * en variables enteras). 0 = error. Los ficheros se leen con bgc_file, asi que funcionan desde paquetes y rutas de busqueda.
 */
#ifndef BGDCORE_AUDIO_H
#define BGDCORE_AUDIO_H

#include <stdint.h>
#include <bgdcore/export.h>
#include <bgdcore/config.h>

#ifdef BGC_WITH_AUDIO
#include <SDL_mixer.h>
#endif

BGC_BEGIN_DECLS

#ifdef BGC_WITH_AUDIO

/* bgc_audio_get_music_type (Mix_MusicType) */
#define BGC_MUSIC_TYPE_NONE            MUS_NONE
#define BGC_MUSIC_TYPE_CMD             MUS_CMD
#define BGC_MUSIC_TYPE_WAV             MUS_WAV
#define BGC_MUSIC_TYPE_MOD             MUS_MOD
#define BGC_MUSIC_TYPE_MID             MUS_MID
#define BGC_MUSIC_TYPE_OGG             MUS_OGG
#define BGC_MUSIC_TYPE_MP3             MUS_MP3
#define BGC_MUSIC_TYPE_MP3_MAD_UNUSED  MUS_MP3_MAD_UNUSED
#define BGC_MUSIC_TYPE_FLAC            MUS_FLAC
#define BGC_MUSIC_TYPE_MODPLUG_UNUSED  MUS_MODPLUG_UNUSED
#define BGC_MUSIC_TYPE_OPUS            MUS_OPUS

/* bgc_audio_is_fading_* (Mix_Fading) */
#define BGC_MIX_NO_FADING   MIX_NO_FADING
#define BGC_MIX_FADING_OUT  MIX_FADING_OUT
#define BGC_MIX_FADING_IN   MIX_FADING_IN

/* todos los canales */
#define BGC_ALL_SOUND  (-1)


enum {
    BGC_AUDIO_MODE_MONO         = 1,
    BGC_AUDIO_MODE_STEREO       = 2,
    BGC_AUDIO_MODE_STEREO_2_1   = 3,
    BGC_AUDIO_MODE_SURROUND_4_1 = 5,
    BGC_AUDIO_MODE_SURROUND_5_1 = 6,
    BGC_AUDIO_MODE_SURROUND_7_1 = 8
};

/* Subsistema de SDL y decodificadores (FLAC, MOD, MP3, OGG, MIDI). Hay que llamarla antes de bgc_audio_init. */
BGC_API void bgc_audio_system_init(void);
BGC_API void bgc_audio_system_finalize(void);

/* Abre el dispositivo. freq se ajusta a 11025/22050/44100/48000; channels = canales de mezcla (1..32). 0 / -1. */
BGC_API int  bgc_audio_init(int freq, int mode, int channels);
BGC_API void bgc_audio_quit(void);
/* libera los sonidos y musicas que el programa no descargo (lo llama bgc_shutdown) */
BGC_API void bgc_audio_release_all(void);
BGC_API int  bgc_audio_is_initialized(void);

/* ---- musica ---- */
BGC_API int64_t bgc_audio_load_music(const char *filename);
BGC_API int bgc_audio_play_music(int64_t id, int loops);
BGC_API int bgc_audio_fade_music_in(int64_t id, int loops, int ms);
BGC_API int bgc_audio_fade_music_in_pos(int64_t id, int loops, int ms, double position);
BGC_API int bgc_audio_fade_music_off(int ms);
BGC_API int bgc_audio_is_fading_music(void);
BGC_API int bgc_audio_unload_music(int64_t id);
BGC_API int bgc_audio_stop_music(void);
BGC_API int bgc_audio_pause_music(void);
BGC_API int bgc_audio_is_paused_music(void);
BGC_API int bgc_audio_resume_music(void);
BGC_API int bgc_audio_is_playing_music(void);
BGC_API int bgc_audio_set_music_volume(int volume);
BGC_API int bgc_audio_get_music_volume(int64_t id);
BGC_API int bgc_audio_music_rewind(void);
BGC_API int bgc_audio_set_music_playback_position(double position);
BGC_API double bgc_audio_get_music_playback_position(int64_t id);
BGC_API double bgc_audio_get_music_duration(int64_t id);
BGC_API double bgc_audio_get_music_loop_start_time(int64_t id);
BGC_API double bgc_audio_get_music_loop_end_time(int64_t id);
BGC_API double bgc_audio_get_music_loop_length_time(int64_t id);

/* ---- efectos ---- */
BGC_API int64_t bgc_audio_load_sound(const char *filename);
BGC_API int bgc_audio_play_sound(int64_t id, int loops, int channel);
BGC_API int bgc_audio_play_sound_timed(int64_t id, int loops, int channel, int ticks);
BGC_API int bgc_audio_fade_sound_in(int64_t id, int loops, int ms, int channel);
BGC_API int bgc_audio_fade_sound_in_timed(int64_t id, int loops, int ms, int channel, int ticks);
BGC_API int bgc_audio_is_fading_channel(int channel);
BGC_API int bgc_audio_unload_sound(int64_t id);
BGC_API int bgc_audio_stop_sound(int channel);
BGC_API int bgc_audio_pause_sound(int channel);
BGC_API int bgc_audio_is_paused_sound(int channel);
BGC_API int bgc_audio_resume_sound(int channel);
BGC_API int bgc_audio_is_playing_sound(int channel);
BGC_API int bgc_audio_fade_channel_off(int channel, int ms);
BGC_API int bgc_audio_set_sound_volume(int64_t sample, int volume);
BGC_API int bgc_audio_set_channel_volume(int channel, int volume);

/* ---- avanzado ---- */
BGC_API int bgc_audio_reserve_channels(int channels);
BGC_API int bgc_audio_set_panning(int channel, int left, int right);
BGC_API int bgc_audio_set_position(int channel, int angle, int dist);
BGC_API int bgc_audio_set_distance(int channel, int dist);
BGC_API int bgc_audio_reverse_stereo(int channel, int flip);
BGC_API int bgc_audio_set_master_volume(int volume);
BGC_API int64_t bgc_audio_expire_channel(int64_t channel, int64_t ticks);

/* ---- grupos ---- */
BGC_API int64_t bgc_audio_group_channel(int64_t channel, int tag);
BGC_API int64_t bgc_audio_group_channels(int64_t from, int64_t to, int tag);
BGC_API int64_t bgc_audio_group_available(int tag);
BGC_API int64_t bgc_audio_group_count(int tag);
BGC_API int64_t bgc_audio_group_oldest(int tag);
BGC_API int64_t bgc_audio_group_newer(int tag);
BGC_API int64_t bgc_audio_group_stop(int tag);
BGC_API int64_t bgc_audio_group_fade_out(int tag, int ms);

/* ---- decodificadores y metadatos ---- */
BGC_API int bgc_audio_get_num_music_decoders(void);
BGC_API const char *bgc_audio_get_music_decoder(int index);
BGC_API int bgc_audio_has_music_decoder(const char *name);
BGC_API int bgc_audio_get_music_type(int64_t id);
BGC_API const char *bgc_audio_get_music_title(int64_t id);
BGC_API const char *bgc_audio_get_music_title_tag(int64_t id);
BGC_API const char *bgc_audio_get_music_artist_tag(int64_t id);
BGC_API const char *bgc_audio_get_music_album_tag(int64_t id);
BGC_API const char *bgc_audio_get_music_copyright_tag(int64_t id);

#endif /* BGC_WITH_AUDIO */

BGC_END_DECLS

#endif
