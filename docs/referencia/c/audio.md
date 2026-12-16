# audio

## Funciones

### `void bgc_audio_system_init(void)`

> Cabecera: Subsistema de SDL y decodificadores (FLAC, MOD, MP3, OGG, MIDI). Hay que llamarla antes de bgc_audio_init.

<!-- contrato:Funciones:bgc_audio_system_init -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_audio_system_finalize(void)`

<!-- contrato:Funciones:bgc_audio_system_finalize -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_init(int freq, int mode, int channels)`

> Cabecera: Abre el dispositivo. freq se ajusta a 11025/22050/44100/48000; channels = canales de mezcla (1..32). 0 / -1.

<!-- contrato:Funciones:bgc_audio_init -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_audio_quit(void)`

<!-- contrato:Funciones:bgc_audio_quit -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_audio_release_all(void)`

> Cabecera: libera los sonidos y musicas que el programa no descargo (lo llama bgc_shutdown)

<!-- contrato:Funciones:bgc_audio_release_all -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_is_initialized(void)`

<!-- contrato:Funciones:bgc_audio_is_initialized -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_audio_load_music(const char *filename)`

> Cabecera: ---- musica ----

<!-- contrato:Funciones:bgc_audio_load_music -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_play_music(int64_t id, int loops)`

<!-- contrato:Funciones:bgc_audio_play_music -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_fade_music_in(int64_t id, int loops, int ms)`

<!-- contrato:Funciones:bgc_audio_fade_music_in -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_fade_music_in_pos(int64_t id, int loops, int ms, double position)`

<!-- contrato:Funciones:bgc_audio_fade_music_in_pos -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_fade_music_off(int ms)`

<!-- contrato:Funciones:bgc_audio_fade_music_off -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_is_fading_music(void)`

<!-- contrato:Funciones:bgc_audio_is_fading_music -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_unload_music(int64_t id)`

<!-- contrato:Funciones:bgc_audio_unload_music -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_stop_music(void)`

<!-- contrato:Funciones:bgc_audio_stop_music -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_pause_music(void)`

<!-- contrato:Funciones:bgc_audio_pause_music -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_is_paused_music(void)`

<!-- contrato:Funciones:bgc_audio_is_paused_music -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_resume_music(void)`

<!-- contrato:Funciones:bgc_audio_resume_music -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_is_playing_music(void)`

<!-- contrato:Funciones:bgc_audio_is_playing_music -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_set_music_volume(int volume)`

<!-- contrato:Funciones:bgc_audio_set_music_volume -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_get_music_volume(int64_t id)`

<!-- contrato:Funciones:bgc_audio_get_music_volume -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_music_rewind(void)`

<!-- contrato:Funciones:bgc_audio_music_rewind -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_set_music_playback_position(double position)`

<!-- contrato:Funciones:bgc_audio_set_music_playback_position -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_audio_get_music_playback_position(int64_t id)`

<!-- contrato:Funciones:bgc_audio_get_music_playback_position -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_audio_get_music_duration(int64_t id)`

<!-- contrato:Funciones:bgc_audio_get_music_duration -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_audio_get_music_loop_start_time(int64_t id)`

<!-- contrato:Funciones:bgc_audio_get_music_loop_start_time -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_audio_get_music_loop_end_time(int64_t id)`

<!-- contrato:Funciones:bgc_audio_get_music_loop_end_time -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_audio_get_music_loop_length_time(int64_t id)`

<!-- contrato:Funciones:bgc_audio_get_music_loop_length_time -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_audio_load_sound(const char *filename)`

> Cabecera: ---- efectos ----

<!-- contrato:Funciones:bgc_audio_load_sound -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_play_sound(int64_t id, int loops, int channel)`

<!-- contrato:Funciones:bgc_audio_play_sound -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_play_sound_timed(int64_t id, int loops, int channel, int ticks)`

<!-- contrato:Funciones:bgc_audio_play_sound_timed -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_fade_sound_in(int64_t id, int loops, int ms, int channel)`

<!-- contrato:Funciones:bgc_audio_fade_sound_in -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_fade_sound_in_timed(int64_t id, int loops, int ms, int channel, int ticks)`

<!-- contrato:Funciones:bgc_audio_fade_sound_in_timed -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_is_fading_channel(int channel)`

<!-- contrato:Funciones:bgc_audio_is_fading_channel -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_unload_sound(int64_t id)`

<!-- contrato:Funciones:bgc_audio_unload_sound -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_stop_sound(int channel)`

<!-- contrato:Funciones:bgc_audio_stop_sound -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_pause_sound(int channel)`

<!-- contrato:Funciones:bgc_audio_pause_sound -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_is_paused_sound(int channel)`

<!-- contrato:Funciones:bgc_audio_is_paused_sound -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_resume_sound(int channel)`

<!-- contrato:Funciones:bgc_audio_resume_sound -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_is_playing_sound(int channel)`

<!-- contrato:Funciones:bgc_audio_is_playing_sound -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_fade_channel_off(int channel, int ms)`

<!-- contrato:Funciones:bgc_audio_fade_channel_off -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_set_sound_volume(int64_t sample, int volume)`

<!-- contrato:Funciones:bgc_audio_set_sound_volume -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_set_channel_volume(int channel, int volume)`

<!-- contrato:Funciones:bgc_audio_set_channel_volume -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_reserve_channels(int channels)`

> Cabecera: ---- avanzado ----

<!-- contrato:Funciones:bgc_audio_reserve_channels -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_set_panning(int channel, int left, int right)`

<!-- contrato:Funciones:bgc_audio_set_panning -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_set_position(int channel, int angle, int dist)`

<!-- contrato:Funciones:bgc_audio_set_position -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_set_distance(int channel, int dist)`

<!-- contrato:Funciones:bgc_audio_set_distance -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_reverse_stereo(int channel, int flip)`

<!-- contrato:Funciones:bgc_audio_reverse_stereo -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_set_master_volume(int volume)`

<!-- contrato:Funciones:bgc_audio_set_master_volume -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_audio_expire_channel(int64_t channel, int64_t ticks)`

<!-- contrato:Funciones:bgc_audio_expire_channel -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_audio_group_channel(int64_t channel, int tag)`

> Cabecera: ---- grupos ----

<!-- contrato:Funciones:bgc_audio_group_channel -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_audio_group_channels(int64_t from, int64_t to, int tag)`

<!-- contrato:Funciones:bgc_audio_group_channels -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_audio_group_available(int tag)`

<!-- contrato:Funciones:bgc_audio_group_available -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_audio_group_count(int tag)`

<!-- contrato:Funciones:bgc_audio_group_count -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_audio_group_oldest(int tag)`

<!-- contrato:Funciones:bgc_audio_group_oldest -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_audio_group_newer(int tag)`

<!-- contrato:Funciones:bgc_audio_group_newer -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_audio_group_stop(int tag)`

<!-- contrato:Funciones:bgc_audio_group_stop -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_audio_group_fade_out(int tag, int ms)`

<!-- contrato:Funciones:bgc_audio_group_fade_out -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_get_num_music_decoders(void)`

> Cabecera: ---- decodificadores y metadatos ----

<!-- contrato:Funciones:bgc_audio_get_num_music_decoders -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `const char *bgc_audio_get_music_decoder(int index)`

<!-- contrato:Funciones:bgc_audio_get_music_decoder -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_has_music_decoder(const char *name)`

<!-- contrato:Funciones:bgc_audio_has_music_decoder -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_audio_get_music_type(int64_t id)`

<!-- contrato:Funciones:bgc_audio_get_music_type -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `const char *bgc_audio_get_music_title(int64_t id)`

<!-- contrato:Funciones:bgc_audio_get_music_title -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `const char *bgc_audio_get_music_title_tag(int64_t id)`

<!-- contrato:Funciones:bgc_audio_get_music_title_tag -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `const char *bgc_audio_get_music_artist_tag(int64_t id)`

<!-- contrato:Funciones:bgc_audio_get_music_artist_tag -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `const char *bgc_audio_get_music_album_tag(int64_t id)`

<!-- contrato:Funciones:bgc_audio_get_music_album_tag -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `const char *bgc_audio_get_music_copyright_tag(int64_t id)`

<!-- contrato:Funciones:bgc_audio_get_music_copyright_tag -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->
