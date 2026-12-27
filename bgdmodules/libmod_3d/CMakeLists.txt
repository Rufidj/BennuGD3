# libmod_3d: motor 3D (src/ = https://github.com/Rufidj/libmod_3d, submodulo). Modulo de terceros: no va dentro de
# libbgdmod ni toca el core; usa solo la API publica de libbgd3core/libbgd3rtm (como bgdmodules/libmod_example).
#
#   mod3_3d      el modulo para bgd3i (import "libmod_3d")
#   g3dnative    el mismo motor y los mismos envoltorios, enlazado solo contra libbgd3core, para `bgd3c -t c`:
#                libmod_3d.bgdn (generado por src/bgd3/gen_native.py) llama a g3dn_*() con firma C.
#
# Dibuja con el renderer de SDL_gpu que use BennuGD3: con OpenGL, dentro de su contexto; con Vulkan, con su mismo dispositivo
# (GPU_SetVulkanDeviceRequest al cargarse, para tener Vulkan 1.3) en una imagen propia que se dibuja como un grafico.
# Necesita el backend SDL_GPU de bgdcore y escritorio (Linux/Windows). G3D_BGD3_VULKAN=0 en ejecucion vuelve a pedir OpenGL.
project(mod_3d C CXX)

set(G3D_SRC ${CMAKE_CURRENT_LIST_DIR}/src)        # el submodulo (raiz del repositorio libmod_3d)
set(G3D_ENGINE ${G3D_SRC}/src)                    # sus fuentes
find_package(OpenGL QUIET)
if(NOT EXISTS ${G3D_ENGINE}/libmod_3d.c)
    message(STATUS "libmod_3d: falta el submodulo (git submodule update --init bgdmodules/libmod_3d/src): no se compila")
    return()
endif()
if(LIBRARY_BUILD_TYPE STREQUAL "STATIC" OR NOT OPENGL_FOUND OR NOT BGC_SDL_GPU_LIBRARY OR ANDROID)
    message(STATUS "libmod_3d: necesita escritorio con OpenGL y SDL_gpu: no se compila")
    return()
endif()

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/${TARGET}/bin/")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/${TARGET}/bin/")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/${TARGET}/bin/")
set(CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake/Modules)
find_package(SDL2 REQUIRED)
find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
    pkg_check_modules(G3D_IMAGE SDL2_image)
endif()
if(NOT G3D_IMAGE_FOUND)
    find_package(SDL2_image REQUIRED)
    set(G3D_IMAGE_INCLUDE_DIRS ${SDL2_IMAGE_INCLUDE_DIR} ${SDL2_image_INCLUDE_DIRS})
    set(G3D_IMAGE_LINK_LIBRARIES ${SDL2_IMAGE_LIBRARY} ${SDL2_image_LIBRARIES})
endif()

include(${G3D_SRC}/libmod_3d_sources.cmake)
list(TRANSFORM SOURCES_LIBMOD_3D PREPEND "${G3D_SRC}/")
list(APPEND SOURCES_LIBMOD_3D ${G3D_SRC}/rhi/g_rhi.c)     # RHI del propio modulo (src/rhi)

# Vulkan: el 3D dibuja con el dispositivo del renderer Vulkan de sdl-gpu (GPU_SetVulkanDeviceRequest / GPU_GetVulkanContext).
# src/rhi/vulkan es el backend Vulkan del RHI y src/third_party/vulkan, volk y las cabeceras de Vulkan.
# Se carga en ejecucion con volk: no hace falta libvulkan para compilar.
option(G3D_VULKAN "libmod_3d: dibujar con el Vulkan de BennuGD3" ON)
if(G3D_VULKAN AND NOT APPLE)
    list(APPEND SOURCES_LIBMOD_3D ${G3D_SRC}/rhi/vulkan/g_rhi_vk.c ${G3D_SRC}/third_party/vulkan/volk.c)
    set(G3D_VK ON)
endif()
set_source_files_properties(${G3D_ENGINE}/libmod_3d_shader.c ${G3D_ENGINE}/libmod_3d_fsr.c ${G3D_ENGINE}/libmod_3d_smaa.c ${G3D_SRC}/third_party/ufbx.c
                            PROPERTIES LANGUAGE CXX)

# Jolt (fisica), incluido en src/third_party/jolt
option(G3D_USE_JOLT "libmod_3d: fisica con Jolt" ON)
if(G3D_USE_JOLT AND EXISTS ${G3D_SRC}/third_party/jolt/Build/CMakeLists.txt)
    list(APPEND SOURCES_LIBMOD_3D ${G3D_ENGINE}/libmod_3d_jolt.cpp)
    set(TARGET_UNIT_TESTS OFF CACHE BOOL "" FORCE)
    set(TARGET_HELLO_WORLD OFF CACHE BOOL "" FORCE)
    set(TARGET_PERFORMANCE_TEST OFF CACHE BOOL "" FORCE)
    set(TARGET_SAMPLES OFF CACHE BOOL "" FORCE)
    set(TARGET_VIEWER OFF CACHE BOOL "" FORCE)
    set(JPH_USE_VK OFF CACHE BOOL "" FORCE)
    set(JPH_USE_DX12 OFF CACHE BOOL "" FORCE)
    set(INTERPROCEDURAL_OPTIMIZATION OFF CACHE BOOL "" FORCE)
    set(CMAKE_POSITION_INDEPENDENT_CODE ON)
    add_subdirectory(${G3D_SRC}/third_party/jolt/Build ${CMAKE_CURRENT_BINARY_DIR}/jolt EXCLUDE_FROM_ALL)
    set_target_properties(Jolt PROPERTIES POSITION_INDEPENDENT_CODE ON INTERPROCEDURAL_OPTIMIZATION OFF)
    set(G3D_JOLT ON)
endif()

set(G3D_INCLUDES ${G3D_ENGINE} ${G3D_SRC}/rhi
    ${CMAKE_SOURCE_DIR}/bgdcore/include ${BGC_SDL_GPU_INCLUDE_DIR}
    ${SDL2_INCLUDE_DIR} ${SDL2_INCLUDE_DIRS} ${G3D_IMAGE_INCLUDE_DIRS} ${INCLUDE_DIRECTORIES})
set(G3D_LIBS ${BGC_SDL_GPU_LIBRARY} ${SDL2_LIBRARY} ${SDL2_LIBRARIES} ${G3D_IMAGE_LINK_LIBRARIES} ${OPENGL_LIBRARIES})
if(NOT WIN32)
    list(APPEND G3D_LIBS m)
endif()
# Windows: opengl32 solo exporta GL 1.1; GLEW carga lo demas (como en BennuGD2). glew.h tiene que ir antes que gl.h en
# cada fuente: se fuerza su inclusion. SDL_image se incluye como <SDL_image.h> y como <SDL2/SDL_image.h>.
if(WIN32)
    find_package(GLEW REQUIRED)
    list(APPEND G3D_LIBS GLEW::GLEW)
    foreach(d ${G3D_IMAGE_INCLUDE_DIRS})
        get_filename_component(p ${d} DIRECTORY)
        list(APPEND G3D_INCLUDES ${p})
    endforeach()
endif()

function(g3d_target t)
    set_target_properties(${t} PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
    target_compile_definitions(${t} PRIVATE __BGD3__ __LIBMOD_3D USE_SDL2_GPU=1)
    target_include_directories(${t} PRIVATE ${G3D_INCLUDES})
    if(G3D_VK)
        target_compile_definitions(${t} PRIVATE G3D_HAVE_VULKAN)
        target_include_directories(${t} PRIVATE ${G3D_SRC}/third_party/vulkan)
        target_link_libraries(${t} ${CMAKE_DL_LIBS})
    endif()
    target_link_libraries(${t} ${G3D_LIBS})
    if(WIN32)
        target_compile_definitions(${t} PRIVATE GLEW_STATIC)     # libglew32.a: sin __imp_ (dllimport)
        target_compile_options(${t} PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:-include GL/glew.h>)
    endif()
    if(G3D_JOLT)
        target_compile_definitions(${t} PRIVATE USE_JOLT)
        target_link_libraries(${t} Jolt)
    endif()
    if(TARGET bgdcore_config)
        add_dependencies(${t} bgdcore_config)
    endif()
endfunction()

# modulo para bgd3i
add_definitions(${EXTRA_CFLAGS})
add_library(mod_3d SHARED ${SOURCES_LIBMOD_3D})
g3d_target(mod_3d)
target_include_directories(mod_3d PRIVATE ${CMAKE_SOURCE_DIR}/bgdapps/include ${CMAKE_SOURCE_DIR}/bgdapps/bgdrtm)
target_link_libraries(mod_3d bgdrtm bgdcore)
# DLSS opcional: complemento aparte (libg3d_dlss.so) solo si esta el SDK de NVIDIA (-DG3D_DLSS_SDK=..., ver src/dlss/dlss.cmake)
include(${G3D_SRC}/dlss/dlss.cmake)
if(TARGET g3d_dlss)
    add_dependencies(mod_3d g3d_dlss)
endif()

# libreria para el C nativo (bgd3c -t c): sin interprete
find_package(Python3 COMPONENTS Interpreter REQUIRED)
set(G3D_NATIVE_WRAP ${CMAKE_CURRENT_BINARY_DIR}/g3d_native_wrap.c)
add_custom_command(OUTPUT ${G3D_NATIVE_WRAP}
    COMMAND ${Python3_EXECUTABLE} ${G3D_SRC}/bgd3/gen_native.py ${CMAKE_CURRENT_BINARY_DIR} "\${DIR}/.."
    DEPENDS ${G3D_SRC}/bgd3/gen_native.py ${G3D_ENGINE}/libmod_3d_exports.h ${G3D_ENGINE}/libmod_3d.c
    VERBATIM)  # VERBATIM: sin el, make pasa ${DIR} al shell, que lo deja vacio, y el .bgdn salia con @libdir /
set(G3D_NATIVE_SOURCES ${SOURCES_LIBMOD_3D})
list(FILTER G3D_NATIVE_SOURCES EXCLUDE REGEX "/libmod_3d\\.c$")
add_library(g3dnative SHARED ${G3D_NATIVE_SOURCES} ${G3D_NATIVE_WRAP})
g3d_target(g3dnative)
target_compile_definitions(g3dnative PRIVATE G3D_NATIVE)
target_link_libraries(g3dnative bgdcore)
# libmod_3d.bgdn esta en el repo (bgdc los recoge al configurar). Si cambian las funciones del modulo, regenerarlo:
#   python3 bgdmodules/libmod_3d/src/bgd3/gen_native.py /tmp/g3d '${DIR}/..' && cp /tmp/g3d/libmod_3d.bgdn bgdmodules/libmod_3d/
