# Juego BGD3 para PS4 con el renderer Vulkan de sdl-gpu. Lo incluye un proyecto configurado con el
# toolchain de ps4-kit:   include(.../ps4_vulkan.cmake)   bgd_ps4_vulkan(<target> <libbgdcore.a> <libSDL2_gpu.a> [libs...])
# Las librerias de mas son las de glslang si sdl-gpu se construyo con VULKAN_SHADERS=ON.
# Variables: PS4_KIT_DIR (el clon de ps4-kit). OPENORBIS viene del toolchain.
include(${PS4_KIT_DIR}/ps4-kit.cmake)

function(bgd_ps4_vulkan target bgdcore sdlgpu)
    set(L ${OPENORBIS}/usr/lib)
    target_sources(${target} PRIVATE ${CMAKE_CURRENT_FUNCTION_LIST_DIR}/ps4_sdl_vulkan.cpp)
    target_compile_features(${target} PRIVATE cxx_std_20)
    target_include_directories(${target} PRIVATE ${OPENORBIS}/usr/include/SDL2)
    ps4_kit_link_mesa(${target})
    ps4_kit_app(${target})
    target_compile_definitions(ps4kit_runtime PRIVATE PS4_KIT_QUIET)   # solo se escribe si algo falla
    foreach(fn SDL_CreateWindow SDL_GetWindowFlags SDL_GetCurrentDisplayMode SDL_Vulkan_LoadLibrary
               SDL_Vulkan_UnloadLibrary SDL_Vulkan_GetVkGetInstanceProcAddr SDL_Vulkan_GetInstanceExtensions
               SDL_Vulkan_CreateSurface SDL_Vulkan_GetDrawableSize SDL_PumpEvents)
        target_link_options(${target} PRIVATE --wrap=${fn})
    endforeach()
    # las librerias de un juego normal (menos la libc++ de OpenOrbis: va la del kit)
    target_link_libraries(${target} PRIVATE ${bgdcore} ${sdlgpu} ${ARGN}
        ${L}/libSDL2_mixer.a ${L}/libvorbisfile.a ${L}/libvorbis.a ${L}/libtheoradec.a ${L}/libogg.a ${L}/libmodplug.a ${L}/libmpg123.a
        ${L}/libopusfile.a ${L}/libopus.a ${L}/libFLAC.a ${L}/libSDL2_image.a ${L}/libpng16.a ${L}/libjpeg.a ${L}/libwebp.a
        ${L}/libSDL2.a ${L}/libsamplerate.a -L${OPENORBIS}/lib -lm -lpthread -lSceSystemService -lSceSysUtil -lSceSysmodule
        -lSceUserService -lSceAudioOut -lScePad -lSceKeyboard -lSceMouse -lScePigletv2VSH)
    # importaciones que envuelve el kit y que solo define la libc
    target_link_options(${target} PRIVATE --undefined=fstatvfs --undefined=getaddrinfo)
endfunction()
