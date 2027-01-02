/* Lo que el compilador lee del modulo */
#ifndef __LIBMOD_EXTRA_EXPORTS
#define __LIBMOD_EXTRA_EXPORTS
#include "bgd2x.h"

DLSYSFUNCS __bgdexport( libmod_extra, functions_exports )[] = {
    FUNC( "TTF_LOAD"                , "S"    , TYPE_INT    , libmod_extra_ttf_load      ),
    FUNC( "TTF_SET_SIZE"            , "II"   , TYPE_INT    , libmod_extra_ttf_set_size  ),
    FUNC( "SYSTEM_KEYBOARD_OPEN"    , "SSII" , TYPE_INT    , libmod_extra_syskb_open    ),
    FUNC( "SYSTEM_KEYBOARD_STATUS"  , ""     , TYPE_INT    , libmod_extra_syskb_status  ),
    FUNC( "SYSTEM_KEYBOARD_OK"      , ""     , TYPE_INT    , libmod_extra_syskb_ok      ),
    FUNC( "SYSTEM_KEYBOARD_TEXT"    , ""     , TYPE_STRING , libmod_extra_syskb_text    ),
    FUNC( "SYSTEM_KEYBOARD_CLOSE"   , ""     , TYPE_INT    , libmod_extra_syskb_close   ),
    FUNC( "PCM_OPEN"                , "II"   , TYPE_INT    , libmod_extra_pcm_open      ),
    FUNC( "PCM_PUSH"                , "IPI"  , TYPE_INT    , libmod_extra_pcm_push      ),
    FUNC( "PCM_QUEUED"              , "I"    , TYPE_INT    , libmod_extra_pcm_queued    ),
    FUNC( "PCM_CLEAR"               , "I"    , TYPE_INT    , libmod_extra_pcm_clear     ),
    FUNC( "PCM_PAUSE"               , "II"   , TYPE_INT    , libmod_extra_pcm_pause     ),
    FUNC( "PCM_CLOSE"               , "I"    , TYPE_INT    , libmod_extra_pcm_close     ),
    FUNC( 0, 0, 0, 0 )
};

void libmod_extra_shot_frame( void );
HOOK __bgdexport( libmod_extra, handler_hooks )[] = {
    { -10000, libmod_extra_shot_frame },     /* despues de todo lo demas */
    { 0, NULL }
};

void __bgdexport( libmod_extra, module_initialize )( void );
void __bgdexport( libmod_extra, module_finalize )( void );
#endif
