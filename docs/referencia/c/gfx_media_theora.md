# gfx_media_theora

## Funciones

### `bgc_thr_id* bgc_gfx_thr_open(const char *fname, const uint32_t timeout)`

> Cabecera: @brief Opens a media file for playback. This function initializes a playback context and begins decoding the media file. @param fname Path to the media file. @param timeout Timeout value in milliseconds for opening the file. @return Pointer to the initialized bgc_thr_id structure, or NULL if the operation fails. /

<!-- contrato:Funciones:bgc_gfx_thr_open -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_thr_update(bgc_thr_id *ctx)`

> Cabecera: @brief Updates the playback context. This function processes the next frame of media, handles audio playback, and updates the playback state. @param ctx Pointer to the bgc_thr_id structure containing playback state. @return 1 if a frame was processed, 0 otherwise. /

<!-- contrato:Funciones:bgc_gfx_thr_update -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_thr_close(bgc_thr_id *ctx)`

> Cabecera: @brief Closes the playback context. This function releases all resources associated with the playback context, including audio and video data, and stops decoding. @param ctx Pointer to the bgc_thr_id structure containing playback state. @return None. /

<!-- contrato:Funciones:bgc_gfx_thr_close -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_thr_get_video_size(bgc_thr_id *ctx, int *w, int *h)`

> Cabecera: @brief Retrieves the size of the video. This function returns the width and height of the current video frame. @param ctx Pointer to the bgc_thr_id structure containing playback state. @param w Pointer to an integer to receive the width of the video. @param h Pointer to an integer to receive the height of the video. @return 0 on success, or -1 if an error occurs. /

<!-- contrato:Funciones:bgc_gfx_thr_get_video_size -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_thr_get_mute(bgc_thr_id *ctx)`

> Cabecera: @brief Retrieves the current mute status. This function returns the current mute status of the audio. @param ctx Pointer to the bgc_thr_id structure containing playback state. @return 1 if muted, 0 if not muted, or -1 if the context is NULL. /

<!-- contrato:Funciones:bgc_gfx_thr_get_mute -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_thr_set_mute(bgc_thr_id *ctx, int status)`

> Cabecera: @brief Sets the mute status. This function sets the mute status of the audio. @param ctx Pointer to the bgc_thr_id structure containing playback state. @param status Mute status (non-zero for mute, zero for unmute). @return None. /

<!-- contrato:Funciones:bgc_gfx_thr_set_mute -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_thr_get_volume(bgc_thr_id *ctx)`

> Cabecera: @brief Retrieves the current volume level. This function returns the current volume level of the audio. @param ctx Pointer to the bgc_thr_id structure containing playback state. @return Volume level (0-128), or -1 if the context is NULL. /

<!-- contrato:Funciones:bgc_gfx_thr_get_volume -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_thr_set_volume(bgc_thr_id *ctx, int volume)`

> Cabecera: @brief Sets the volume level. This function sets the volume level of the audio. @param ctx Pointer to the bgc_thr_id structure containing playback state. @param volume New volume level (0-128). @return Previous volume level, or -1 if the context is NULL or volume is out of range. /

<!-- contrato:Funciones:bgc_gfx_thr_set_volume -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_thr_pause(bgc_thr_id *ctx, int action)`

> Cabecera: @brief Pauses or unpauses playback. This function sets the playback state to paused or playing. @param ctx Pointer to the bgc_thr_id structure containing playback state. @param action Action to perform (0 to unpause, 1 to pause). @return None. /

<!-- contrato:Funciones:bgc_gfx_thr_pause -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_thr_get_state(bgc_thr_id *ctx)`

> Cabecera: @brief Retrieves the current playback state. This function returns the current state of playback. @param ctx Pointer to the bgc_thr_id structure containing playback state. @return Playback state (BGC_MEDIA_STATUS_ERROR, BGC_MEDIA_STATUS_ENDED, BGC_MEDIA_STATUS_PAUSED, or BGC_MEDIA_STATUS_PLAYING). /

<!-- contrato:Funciones:bgc_gfx_thr_get_state -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_thr_get_time(bgc_thr_id *ctx)`

> Cabecera: @brief Retrieves the current playback time. This function returns the current playback time in milliseconds. @param ctx Pointer to the bgc_thr_id structure containing playback state. @return Playback time in milliseconds, or 0 if the context is NULL. /

<!-- contrato:Funciones:bgc_gfx_thr_get_time -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->
