#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <bgdcore/rterror.h>

static int64_t g_code;
static char    g_msg[256];

void bgc_rt_error_set(int64_t code, const char *message) {
    g_code = code;
    strncpy(g_msg, message ? message : "", sizeof g_msg - 1);
    g_msg[sizeof g_msg - 1] = 0;
}
int64_t     bgc_rt_error_code(void)    { return g_code; }
const char *bgc_rt_error_message(void) { return g_msg; }

static int g_pending;

static void ( *g_report )( const char * );
void bgc_fatal_set_report(void (*report)(const char *message)) { g_report = report; }
void bgc_fatal_message(const char *message) {
    fprintf(stderr, "%s\n", message);
    if (g_report) g_report(message);
}

int bgc_rt_error_raise(int64_t code, const char *message) {
    bgc_rt_error_set(code, message);
    g_pending = 1;
    return 1;
}
int  bgc_rt_error_pending(void)       { return g_pending; }
void bgc_rt_error_clear_pending(void) { g_pending = 0; }
void bgc_rt_error_flush(void) {
    if (!g_pending) return;
    g_pending = 0;
    char full[300];
    snprintf(full, sizeof full, "ERROR: Runtime error - %s", g_msg);
    bgc_fatal_message(full);
    exit(0);                                 /* como el resto de errores de ejecucion fatales de BGD */
}
