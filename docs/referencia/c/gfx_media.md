# gfx_media

## Funciones

### `void bgc_gfx_media_init(void)`

> Cabecera: @brief Initializes the media subsystem. This function initializes the necessary components for media playback, such as the SDL audio subsystem. /

<!-- contrato:Funciones:bgc_gfx_media_init -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_media_exit(void)`

> Cabecera: @brief Cleans up and shuts down the media subsystem. This function cleans up resources used by the media subsystem and shuts down any subsystems that were initialized. /

<!-- contrato:Funciones:bgc_gfx_media_exit -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_media * bgc_gfx_media_load(const char *media, int64_t *graph_id, int timeout)`

> Cabecera: @brief Loads media and prepares it for playback. This function initializes a new bgc_media structure and prepares it for playback by opening the media file and setting up necessary resources. @param media Pointer to a string containing the media file name or identifier. @param graph_id Pointer to a variable that will receive the graph identifier. @param timeout Timeout value for media operations. @return Pointer to a bgc_media structure if successful, or NULL if an error occurs. /

<!-- contrato:Funciones:bgc_gfx_media_load -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_media_unload(bgc_media *mh)`

> Cabecera: @brief Unloads and frees resources associated with the media. This function releases any resources associated with the bgc_media structure and deallocates it. @param mh Pointer to the bgc_media structure to be unloaded. /

<!-- contrato:Funciones:bgc_gfx_media_unload -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_media_play(bgc_media *mh)`

> Cabecera: @brief Starts media playback. This function starts playing the media. If the media was previously stopped or ended, it will be reopened. @param mh Pointer to the bgc_media structure. @return 0 if successful, or -1 if an error occurs. /

<!-- contrato:Funciones:bgc_gfx_media_play -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_media_pause_action(bgc_media *mh, int do_pause)`

> Cabecera: @brief Pauses or resumes media playback. This function sets the media playback to paused or resumed based on the provided action flag. @param mh Pointer to the bgc_media structure. @param do_pause Flag indicating whether to pause (non-zero) or resume (zero) playback. /

<!-- contrato:Funciones:bgc_gfx_media_pause_action -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_media_pause(bgc_media *mh)`

> Cabecera: @brief Pauses media playback. This function pauses the media playback. @param mh Pointer to the bgc_media structure. /

<!-- contrato:Funciones:bgc_gfx_media_pause -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_media_resume(bgc_media *mh)`

> Cabecera: @brief Resumes media playback. This function resumes the media playback if it was paused. @param mh Pointer to the bgc_media structure. /

<!-- contrato:Funciones:bgc_gfx_media_resume -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_media_stop(bgc_media *mh)`

> Cabecera: @brief Stops media playback. This function stops the media playback and releases the media resources. @param mh Pointer to the bgc_media structure. /

<!-- contrato:Funciones:bgc_gfx_media_stop -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_gfx_media_get_time(bgc_media *mh)`

> Cabecera: @brief Retrieves the current playback time of the media. This function returns the current playback time in milliseconds. @param mh Pointer to the bgc_media structure. @return Current playback time in milliseconds. Returns -1 if the bgc_media structure is NULL. /

<!-- contrato:Funciones:bgc_gfx_media_get_time -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_gfx_media_get_duration(bgc_media *mh)`

> Cabecera: @brief Retrieves the duration of the media. This function returns the total duration of the media in milliseconds. If the duration cannot be determined, it returns -1. @param mh Pointer to the bgc_media structure. @return Duration of the media in milliseconds. Returns -1 if the duration cannot be determined or if the bgc_media structure is NULL. /

<!-- contrato:Funciones:bgc_gfx_media_get_duration -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_media_get_status(bgc_media *mh)`

> Cabecera: @brief Retrieves the current playback status of the media. This function returns the current playback status of the media. @param mh Pointer to the bgc_media structure. @return Playback status code, one of BGC_MEDIA_STATUS_ERROR, BGC_MEDIA_STATUS_STOPPED, BGC_MEDIA_STATUS_PLAYING, BGC_MEDIA_STATUS_PAUSED, or BGC_MEDIA_STATUS_ENDED. Returns BGC_MEDIA_STATUS_ERROR if the bgc_media structure is NULL. /

<!-- contrato:Funciones:bgc_gfx_media_get_status -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_media_get_mute(bgc_media *mh)`

> Cabecera: @brief Retrieves the mute status of the media. This function returns the current mute status of the media. @param mh Pointer to the bgc_media structure. @return Mute status, 1 if muted, 0 if not muted. Returns -1 if the bgc_media structure is NULL. /

<!-- contrato:Funciones:bgc_gfx_media_get_mute -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_media_set_mute(bgc_media *mh, int status)`

> Cabecera: @brief Sets the mute status of the media. This function sets the mute status of the media. @param mh Pointer to the bgc_media structure. @param status Mute status, 1 to mute, 0 to unmute. /

<!-- contrato:Funciones:bgc_gfx_media_set_mute -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_media_get_volume(bgc_media *mh)`

> Cabecera: @brief Retrieves the volume level of the media. This function returns the current volume level of the media. @param mh Pointer to the bgc_media structure. @return Volume level of the media. Returns -1 if the bgc_media structure is NULL. /

<!-- contrato:Funciones:bgc_gfx_media_get_volume -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_media_set_volume(bgc_media *mh, int volume)`

> Cabecera: @brief Sets the volume level of the media. This function sets the volume level of the media. @param mh Pointer to the bgc_media structure. @param volume Volume level to set. @return Volume level set. Returns -1 if the bgc_media structure is NULL. /

<!-- contrato:Funciones:bgc_gfx_media_set_volume -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->
