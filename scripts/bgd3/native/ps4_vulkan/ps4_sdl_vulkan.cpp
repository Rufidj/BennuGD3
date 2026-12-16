// PS4: las llamadas SDL_Vulkan_* que hace el renderer Vulkan de SDL_gpu, sobre RADV y el presentador
// de ps4-kit (ps4_vk_wsi). El SDL2 de PS4 no las tiene y su controlador de video exige Piglet, asi que
// SDL usa el video "dummy" y todo se engancha con --wrap (ver ps4_vulkan.cmake).
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>
#include <SDL.h>
#include <SDL_vulkan.h>
#include <cstdio>
#include <cstdlib>
#include <sys/stat.h>
#include <ctime>
#include <orbis/UserService.h>
#include "ps4_vk_wsi.h"

extern "C" {
SDL_Window* __real_SDL_CreateWindow(const char*, int, int, int, int, Uint32);
Uint32 __real_SDL_GetWindowFlags(SDL_Window*);
void __real_SDL_PumpEvents(void);
// Teclado y raton USB (parche de SDL2 de scripts/bgd3/native/ps4_sdl2_input.sh): los leia el video de PS4
void PS4_InitInput(void);
void PS4_PollInput(void);
// internas de SDL2 (SDL_mouse.c, SDL_keyboard.c): el video de PS4 daba el foco a su ventana
void SDL_SetMouseFocus(SDL_Window*);
void SDL_SetKeyboardFocus(SDL_Window*);
}

// Solo fallos: ps4-kit anota las caidas (senales) en <carpeta>/crash.log, y los errores fatales de BGD van al mismo sitio.
extern "C" {
#ifdef BGD_PS4_DATA_DIR
extern const char ps4_diag_config_data_dir[] = BGD_PS4_DATA_DIR;
#endif
const char* ps4_diag_crash_log_path(void);
void bgc_fatal_set_report(void (*report)(const char*));
}

namespace {

void report_fatal(const char* message) {
    if (FILE* f = fopen(ps4_diag_crash_log_path(), "a")) {
        char when[32] = "";
        const time_t now = time(nullptr);
        if (const tm* t = localtime(&now)) strftime(when, sizeof when, "%Y-%m-%d %H:%M:%S ", t);
        fprintf(f, "%s%s\n", when, message);
        fclose(f);
    }
}

// Sin el controlador de video de PS4 hay que hacer aqui lo que el hacia para mando y audio, y la
// ventana "dummy" nunca tiene el foco: sin la segunda variable SDL descarta los botones.
__attribute__((constructor)) void use_dummy_video() {
    bgc_fatal_set_report(report_fatal);
    setenv("SDL_VIDEODRIVER", "dummy", 1);
    setenv("SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS", "1", 1);
    OrbisUserServiceInitializeParams param{};
    param.priority = ORBIS_KERNEL_PRIO_FIFO_LOWEST;
    sceUserServiceInitialize(&param);
}

SDL_Window* vulkan_window;  // La que pidio SDL_WINDOW_VULKAN

}  // namespace

extern "C" {

SDL_Window* __wrap_SDL_CreateWindow(const char* title, int x, int y, int w, int h, Uint32 flags) {
    SDL_Window* window = __real_SDL_CreateWindow(title, x, y, w, h, flags & ~(Uint32)(SDL_WINDOW_VULKAN | SDL_WINDOW_OPENGL));
    if (flags & SDL_WINDOW_VULKAN) vulkan_window = window;
    return window;
}

Uint32 __wrap_SDL_GetWindowFlags(SDL_Window* window) {
    Uint32 flags = __real_SDL_GetWindowFlags(window);
    return window && window == vulkan_window ? flags | SDL_WINDOW_VULKAN : flags;
}

// El video "dummy" dice 1024x768; la salida de la consola es 1080p
int __wrap_SDL_GetCurrentDisplayMode(int, SDL_DisplayMode* mode) {
    *mode = SDL_DisplayMode{SDL_PIXELFORMAT_ARGB8888, (int)ps4kit::kScreenWidth, (int)ps4kit::kScreenHeight, 60, nullptr};
    return 0;
}

void __wrap_SDL_PumpEvents(void) {
    static bool input_ready = false;
    if (!input_ready && SDL_WasInit(SDL_INIT_VIDEO)) {
        PS4_InitInput();
        input_ready = true;
    }
    if (input_ready) {
        // sin foco, el puntero del raton no se limita a la ventana
        if (vulkan_window && SDL_GetMouseFocus() != vulkan_window) {
            SDL_SetKeyboardFocus(vulkan_window);
            SDL_SetMouseFocus(vulkan_window);
        }
        PS4_PollInput();
    }
    __real_SDL_PumpEvents();
}

int __wrap_SDL_Vulkan_LoadLibrary(const char*) { return 0; }
void __wrap_SDL_Vulkan_UnloadLibrary(void) {}
void* __wrap_SDL_Vulkan_GetVkGetInstanceProcAddr(void) { return ps4kit::vk_get_instance_proc_addr(); }

SDL_bool __wrap_SDL_Vulkan_GetInstanceExtensions(SDL_Window*, unsigned int* count, const char** names) {
    static const char* const extensions[] = {VK_KHR_SURFACE_EXTENSION_NAME, VK_EXT_HEADLESS_SURFACE_EXTENSION_NAME};
    if (names) {
        if (*count < 2) return SDL_FALSE;
        names[0] = extensions[0];
        names[1] = extensions[1];
    }
    *count = 2;
    return SDL_TRUE;
}

SDL_bool __wrap_SDL_Vulkan_CreateSurface(SDL_Window*, VkInstance instance, VkSurfaceKHR* surface) {
    auto create = (PFN_vkCreateHeadlessSurfaceEXT)ps4kit::vk_get_instance_proc_addr_fn()(instance, "vkCreateHeadlessSurfaceEXT");
    VkHeadlessSurfaceCreateInfoEXT info{VK_STRUCTURE_TYPE_HEADLESS_SURFACE_CREATE_INFO_EXT};
    return create && create(instance, &info, nullptr, surface) == VK_SUCCESS ? SDL_TRUE : SDL_FALSE;
}

void __wrap_SDL_Vulkan_GetDrawableSize(SDL_Window*, int* w, int* h) {
    if (w) *w = (int)ps4kit::kScreenWidth;
    if (h) *h = (int)ps4kit::kScreenHeight;
}

}  // extern "C"
