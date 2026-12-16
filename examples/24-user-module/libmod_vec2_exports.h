/* Declarations that the compiler (bgd3c) reads from the module. */
#ifndef __LIBMOD_VEC2_EXPORTS
#define __LIBMOD_VEC2_EXPORTS

#include "bgddl.h"

char * __bgdexport( libmod_vec2, globals_def ) =
    "STRUCT vec2_info\n"
    "   INT calls = 0;\n"
    "END\n";

char * __bgdexport( libmod_vec2, locals_def ) =
    "INT vec2_hits = 0;\n";

DLSYSFUNCS __bgdexport( libmod_vec2, functions_exports )[] = {
    FUNC( "VEC2_DOT"    , "DDDD" , TYPE_DOUBLE , libmod_vec2_dot    ),
    FUNC( "VEC2_LENGTH" , "DD"   , TYPE_DOUBLE , libmod_vec2_length ),
    FUNC( "VEC2_HASH"   , "S"    , TYPE_INT    , libmod_vec2_hash   ),
    FUNC( "VEC2_NAME"   , ""     , TYPE_STRING , libmod_vec2_name   ),
    FUNC( "VEC2_HIT"    , ""     , TYPE_INT    , libmod_vec2_hit    ),
    FUNC( "VEC2_CALLS"  , ""     , TYPE_INT    , libmod_vec2_calls  ),
    FUNC( 0             , 0      , 0           , 0                  )
};

#endif
