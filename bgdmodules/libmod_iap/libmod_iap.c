#include "bgddl.h"
BGD_ABI_EXPORT_EXACT
#include "dlvaracc.h"
#include "xstrings.h"

#include <bgdcore/iap.h>

static int64_t new_string( const char * s ) {
    int64_t r = string_new( ( unsigned char * ) s );
    string_use( r );
    return r;
}

int64_t libmod_iap_initialize( INSTANCE * my, int64_t * params ) { return bgc_iap_initialize(); }
int64_t libmod_iap_poll_event( INSTANCE * my, int64_t * params ) { return bgc_iap_poll_event(); }

int64_t libmod_iap_purchase( INSTANCE * my, int64_t * params ) {
    int64_t r = bgc_iap_purchase( ( const char * ) string_get( params[0] ) );
    string_discard( params[0] );
    return r;
}

int64_t libmod_iap_consume( INSTANCE * my, int64_t * params ) {
    int64_t r = bgc_iap_consume( ( const char * ) string_get( params[0] ) );
    string_discard( params[0] );
    return r;
}

int64_t libmod_iap_get_price( INSTANCE * my, int64_t * params ) {
    int64_t r = new_string( bgc_iap_get_price( ( const char * ) string_get( params[0] ) ) );
    string_discard( params[0] );
    return r;
}

int64_t libmod_iap_get_last_purchase_sku( INSTANCE * my, int64_t * params ) { return new_string( bgc_iap_get_last_purchase_sku() ); }
int64_t libmod_iap_get_last_purchase_token( INSTANCE * my, int64_t * params ) { return new_string( bgc_iap_get_last_purchase_token() ); }

void __bgdexport( libmod_iap, module_initialize )() {}
void __bgdexport( libmod_iap, module_finalize )() {}

#include "libmod_iap_exports.h"
