/* Declaraciones que el COMPILADOR (bgdc) lee de este modulo: constantes, variables y funciones. */
#ifndef __LIBMOD_EXAMPLE_EXPORTS
#define __LIBMOD_EXAMPLE_EXPORTS

#include "bgddl.h"

DLCONSTANT __bgdexport( libmod_example, constants_def )[] = {
    { "EXAMPLE_VERSION" , TYPE_INT , 1 },
    { NULL              , 0        , 0 }
};

char * __bgdexport( libmod_example, globals_def ) =
    "STRUCT example_info\n"
    "   INT calls = 0;\n"
    "END\n";

char * __bgdexport( libmod_example, locals_def ) =
    "INT example_counter = 0;\n";

DLSYSFUNCS __bgdexport( libmod_example, functions_exports )[] = {
    FUNC( "EXAMPLE_ADD"  , "II" , TYPE_INT , libmod_example_add  ),
    FUNC( "EXAMPLE_BUMP" , "I"  , TYPE_INT , libmod_example_bump ),
    FUNC( "EXAMPLE_FAIL" , "I"  , TYPE_INT , libmod_example_fail ),
    FUNC( 0              , 0    , 0        , 0                   )
};

#endif
