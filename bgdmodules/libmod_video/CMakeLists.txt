# libmod_video: reproduccion de video/audio con FFmpeg (traido de BennuGD2; ver README.md y video_host.h).
# FFmpeg: -DFFMPEG_INCLUDE_DIRS=... -DFFMPEG_LIBRARIES=... o pkg-config (libavformat libavcodec libswscale libswresample libavutil).
project(mod_video C)
if(LIBRARY_BUILD_TYPE STREQUAL "STATIC" OR NOT BGC_SDL_GPU_LIBRARY)
    return()
endif()
if(NOT FFMPEG_LIBRARIES)
    find_package(PkgConfig QUIET)
    if(PkgConfig_FOUND)
        pkg_check_modules(FFMPEG QUIET libavformat libavcodec libswscale libswresample libavutil)
    endif()
endif()
if(NOT FFMPEG_LIBRARIES)
    message(STATUS "libmod_video: falta FFmpeg: no se compila")
    return()
endif()
include(${CMAKE_SOURCE_DIR}/bgdmodules/bgd2x/bgd2x.cmake)
set(CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake/Modules)
find_package(SDL2 REQUIRED)
find_package(SDL2_mixer QUIET)
set(d ${CMAKE_CURRENT_SOURCE_DIR})
set(libs ${BGC_SDL_GPU_LIBRARY} ${SDL2_LIBRARY} ${SDL2_LIBRARIES} ${SDLMIXER_LIBRARY} ${SDL2_MIXER_LIBRARIES} ${FFMPEG_LINK_LIBRARIES} ${FFMPEG_LIBRARIES})
if(WIN32)
    list(APPEND libs ws2_32 iphlpapi)
endif()
bgd2x_module(video WRAPPERS ${d}/libmod_video.c
             SOURCES ${d}/dlna.c ${d}/torrent.c ${d}/upload.c ${d}/libmod_video_hwdec.c ${d}/libmod_video_ndl.c
             INCLUDES ${SDL2_INCLUDE_DIR} ${SDL2_INCLUDE_DIRS} ${SDLMIXER_INCLUDE_DIR} ${SDL2_MIXER_INCLUDE_DIRS} ${BGC_SDL_GPU_INCLUDE_DIR} ${FFMPEG_INCLUDE_DIRS}
             LIBS ${libs} DEFS USE_SDL2_GPU=1)
