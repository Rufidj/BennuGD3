/* Lo que el compilador lee del modulo */
#ifndef __LIBMOD_NETX_EXPORTS
#define __LIBMOD_NETX_EXPORTS
#include "bgd2x.h"

DLSYSFUNCS __bgdexport( libmod_netx, functions_exports )[] = {
    FUNC( "NET_UDP_OPEN"                , "I"           , TYPE_POINTER  , libmod_netx_udp_open                   ),
    FUNC( "NET_UDP_SENDTO"              , "PSIPI"       , TYPE_INT      , libmod_netx_udp_sendto                 ),
    FUNC( "NET_UDP_RECV"                , "PPI"         , TYPE_INT      , libmod_netx_udp_recv                   ),
    FUNC( "NET_UDP_FROM_IP"             , "P"           , TYPE_STRING   , libmod_netx_udp_from_ip                ),
    FUNC( "NET_UDP_FROM_PORT"           , "P"           , TYPE_INT      , libmod_netx_udp_from_port              ),
    FUNC( "NET_UDP_CLOSE"               , "P"           , TYPE_INT      , libmod_netx_udp_close                  ),
    FUNC( "NET_UDP_STUN"                , "PSI"         , TYPE_STRING   , libmod_netx_udp_stun                   ),
    FUNC( "NET_VOICE_START"             , ""            , TYPE_INT      , libmod_netx_voice_start                ),
    FUNC( "NET_VOICE_STOP"              , ""            , TYPE_INT      , libmod_netx_voice_stop                 ),
    FUNC( "NET_VOICE_ENCODE"            , "PII"         , TYPE_INT      , libmod_netx_voice_encode               ),
    FUNC( "NET_VOICE_DECODE"            , "IPI"         , TYPE_INT      , libmod_netx_voice_decode               ),
    FUNC( "NET_VOICE_SPEAKING"          , "I"           , TYPE_INT      , libmod_netx_voice_speaking             ),
    FUNC( "NET_VOICE_LEVEL"             , ""            , TYPE_INT      , libmod_netx_voice_level                ),
    FUNC( "NET_VOICE_VOLUME"            , "I"           , TYPE_INT      , libmod_netx_voice_volume               ),
    FUNC( "NET_VOICE_GATE"              , "I"           , TYPE_INT      , libmod_netx_voice_gate                 ),
    FUNC( "NET_GETLOCALADDR"            , ""            , TYPE_STRING   , libmod_netx_getlocaladdr               ),
    FUNC( 0, 0, 0, 0 )
};
#endif
