/* libbgdcore - ventana. Port de las funciones de libmod_gfx/m_wm.c de BGD2. */
#if defined(_WIN32) && !defined(_WIN32_WINNT)
#define _WIN32_WINNT 0x0600          /* SetProcessDPIAware */
#endif
#include <SDL.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include <bgdcore/sdl_interop.h>

#define WIN bgc_gfx_gWindow
#define PUT_(p, v) do { if (p) *(p) = (v); } while (0)

#define SIMPLE(name, call) int name(void) { if (!WIN) return 0; call(WIN); return 1; }
SIMPLE(bgc_gfx_window_show,     SDL_ShowWindow)
SIMPLE(bgc_gfx_window_hide,     SDL_HideWindow)
SIMPLE(bgc_gfx_window_minimize, SDL_MinimizeWindow)
SIMPLE(bgc_gfx_window_maximize, SDL_MaximizeWindow)
SIMPLE(bgc_gfx_window_restore,  SDL_RestoreWindow)
SIMPLE(bgc_gfx_window_raise,    SDL_RaiseWindow)

int bgc_gfx_window_move(int64_t x, int64_t y) {
    if (!WIN || bgc_gfx_fullscreen) return 0;
    SDL_SetWindowPosition(WIN, (int)x, (int)y);
    return 1;
}

int bgc_gfx_window_get_pos(int64_t *x, int64_t *y) {
    int px = 0, py = 0;
    if (!WIN) return 0;
    if (bgc_gfx_fullscreen) return -1;
    SDL_GetWindowPosition(WIN, &px, &py);
    PUT_(x, px); PUT_(y, py);
    return 1;
}

int bgc_gfx_window_get_size(int64_t *w, int64_t *h, int64_t *max_w, int64_t *max_h, int64_t *min_w, int64_t *min_h) {
    int a = 0, b = 0;
    if (!WIN) return 0;
    SDL_GetWindowSize(WIN, &a, &b);        PUT_(w, a);     PUT_(h, b);
    SDL_GetWindowMaximumSize(WIN, &a, &b); PUT_(max_w, a); PUT_(max_h, b);
    SDL_GetWindowMinimumSize(WIN, &a, &b); PUT_(min_w, a); PUT_(min_h, b);
    return 1;
}

int bgc_gfx_desktop_get_size(int64_t *w, int64_t *h) {
    SDL_DisplayMode mode;
    if (SDL_GetDesktopDisplayMode(0, &mode) < 0) return -1;
    PUT_(w, mode.w); PUT_(h, mode.h);
    return 1;
}

int bgc_gfx_display_get_orientation(void) {
    int index;
    if (!WIN) return SDL_ORIENTATION_UNKNOWN;
    index = SDL_GetWindowDisplayIndex(WIN);
    if (index < 0) return SDL_ORIENTATION_UNKNOWN;
    return (int)SDL_GetDisplayOrientation(index);
}

int bgc_gfx_window_set_dpi_aware(void) {
#ifdef _WIN32
    SetProcessDPIAware();
#endif
    return 1;
}
