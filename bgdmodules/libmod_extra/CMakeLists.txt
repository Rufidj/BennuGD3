# libmod_extra: TTF (FreeType) y teclado del sistema, traidos de BennuGD2 (ver libmod_extra.c).
project(mod_extra C)
include(${CMAKE_SOURCE_DIR}/bgdmodules/bgd2x/bgd2x.cmake)
if(LIBRARY_BUILD_TYPE STREQUAL "STATIC")
    bgd2x_empty_lib(mod_extra)
    return()
endif()
find_package(Freetype QUIET)
if(NOT FREETYPE_FOUND)
    message(STATUS "libmod_extra: falta FreeType: no se compila")
    bgd2x_empty_lib(mod_extra)
    return()
endif()
set(CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake/Modules)
find_package(SDL2 REQUIRED)
bgd2x_module(extra WRAPPERS ${CMAKE_CURRENT_SOURCE_DIR}/libmod_extra.c
             INCLUDES ${SDL2_INCLUDE_DIR} ${SDL2_INCLUDE_DIRS} ${FREETYPE_INCLUDE_DIRS} ${BGC_SDL_GPU_INCLUDE_DIR}
             LIBS ${SDL2_LIBRARY} ${SDL2_LIBRARIES} ${FREETYPE_LIBRARIES})
