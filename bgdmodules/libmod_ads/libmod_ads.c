#include "bgddl.h"
BGD_ABI_EXPORT_EXACT
#include "dlvaracc.h"
#include "xstrings.h"


#include <bgdcore/ads.h>

int64_t libmod_ads_initialize( INSTANCE * my, int64_t * params ) {
    return bgc_ads_initialize(  );
}

int64_t libmod_ads_load_interstitial( INSTANCE * my, int64_t * params ) {
    int64_t r = bgc_ads_load_interstitial( ( const char * ) string_get( params[0] ) );
    string_discard( params[0] );
    return r;
}

int64_t libmod_ads_show_interstitial( INSTANCE * my, int64_t * params ) {
    return bgc_ads_show_interstitial(  );
}

int64_t libmod_ads_is_interstitial_loaded( INSTANCE * my, int64_t * params ) {
    return bgc_ads_is_interstitial_loaded(  );
}

int64_t libmod_ads_load_rewarded( INSTANCE * my, int64_t * params ) {
    int64_t r = bgc_ads_load_rewarded( ( const char * ) string_get( params[0] ) );
    string_discard( params[0] );
    return r;
}

int64_t libmod_ads_show_rewarded( INSTANCE * my, int64_t * params ) {
    return bgc_ads_show_rewarded(  );
}

int64_t libmod_ads_is_rewarded_loaded( INSTANCE * my, int64_t * params ) {
    return bgc_ads_is_rewarded_loaded(  );
}

int64_t libmod_ads_poll_event( INSTANCE * my, int64_t * params ) {
    return bgc_ads_poll_event(  );
}

int64_t libmod_ads_show_banner( INSTANCE * my, int64_t * params ) {
    int64_t r = bgc_ads_show_banner( ( const char * ) string_get( params[0] ), params[1] );
    string_discard( params[0] );
    return r;
}

int64_t libmod_ads_hide_banner( INSTANCE * my, int64_t * params ) {
    return bgc_ads_hide_banner(  );
}

int64_t libmod_ads_check_consent( INSTANCE * my, int64_t * params ) {
    return bgc_ads_check_consent(  );
}

int64_t libmod_ads_show_consent_form( INSTANCE * my, int64_t * params ) {
    return bgc_ads_show_consent_form(  );
}

int64_t libmod_ads_set_child_directed( INSTANCE * my, int64_t * params ) {
    return bgc_ads_set_child_directed( params[0] );
}


void __bgdexport( libmod_ads, module_initialize )() {
}

/* --------------------------------------------------------------------------- */

void __bgdexport( libmod_ads, module_finalize )() {
}

/* --------------------------------------------------------------------------- */

#include "libmod_ads_exports.h"

