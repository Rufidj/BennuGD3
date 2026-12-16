/* Funciones de acceso al estado global de gfx (bgdcore/gfx/state_access.h). */
#include <bgdcore/gfx.h>
#include <bgdcore/gfx/state_access.h>

#define SCROLL_OK(n) ((n) >= 0 && (n) < BGC_MAX_SCROLLS)

void bgc_gfx_scroll_set_pos(int64_t n, double x0, double y0) {
    if (!SCROLL_OK(n)) return;
    bgc_gfx_state.scroll_extra[n].x0 = x0;
    bgc_gfx_state.scroll_extra[n].y0 = y0;
}
int bgc_gfx_scroll_get_pos(int64_t n, double *x0, double *y0) {
    if (!SCROLL_OK(n)) return -1;
    if (x0) *x0 = bgc_gfx_state.scroll_extra[n].x0;
    if (y0) *y0 = bgc_gfx_state.scroll_extra[n].y0;
    return 0;
}
void bgc_gfx_scroll_set_camera(int64_t n, int64_t instance_id) { if (SCROLL_OK(n)) bgc_gfx_state.scroll_extra[n].camera = instance_id; }
void bgc_gfx_scroll_set_ratio(int64_t n, double ratio)         { if (SCROLL_OK(n)) bgc_gfx_state.scroll_extra[n].ratio = ratio; }
void bgc_gfx_scroll_set_speed(int64_t n, double speed)         { if (SCROLL_OK(n)) bgc_gfx_state.scroll_extra[n].speed = speed; }
void bgc_gfx_scroll_set_z(int64_t n, int64_t z)                { if (SCROLL_OK(n)) bgc_gfx_state.scroll_extra[n].z = z; }
void bgc_gfx_scroll_set_follow(int64_t n, int64_t other)       { if (SCROLL_OK(n)) bgc_gfx_state.scroll_extra[n].follows = other; }
void bgc_gfx_scroll_set_camera_regions(int64_t n, int64_t region1, int64_t region2) {
    if (!SCROLL_OK(n)) return;
    bgc_gfx_state.scroll_extra[n].region1 = region1;
    bgc_gfx_state.scroll_extra[n].region2 = region2;
}

void bgc_gfx_text_set_default_color(uint8_t r, uint8_t g, uint8_t b) {
    bgc_gfx_state.text.color_r = r; bgc_gfx_state.text.color_g = g; bgc_gfx_state.text.color_b = b;
}
void bgc_gfx_text_set_default_alpha(uint8_t alpha)  { bgc_gfx_state.text.alpha = alpha; }
void bgc_gfx_text_set_default_z(int64_t z)          { bgc_gfx_state.text.z = z; }
void bgc_gfx_text_set_default_region(int64_t region) { bgc_gfx_state.text.region = region; }

void bgc_gfx_background_set_graph(int64_t file, int64_t graph) { bgc_gfx_state.background.file = file; bgc_gfx_state.background.graph = graph; }
void bgc_gfx_background_set_color(uint8_t r, uint8_t g, uint8_t b) {
    bgc_gfx_state.background.color_r = r; bgc_gfx_state.background.color_g = g; bgc_gfx_state.background.color_b = b;
}
void bgc_gfx_background_set_flags(int64_t flags) { bgc_gfx_state.background.flags = flags; }

int  bgc_gfx_wm_exit_requested(void) { return bgc_gfx_state.wm_info.exit_status != 0; }
void bgc_gfx_wm_request_exit(void)   { bgc_gfx_state.wm_info.exit_status = 1; }
void bgc_gfx_wm_clear_exit(void)     { bgc_gfx_state.wm_info.exit_status = 0; }
int  bgc_gfx_wm_is_focused(void)     { return bgc_gfx_state.wm_info.focus_status != 0; }
int  bgc_gfx_wm_is_visible(void)     { return bgc_gfx_state.wm_info.window_status != 0; }
