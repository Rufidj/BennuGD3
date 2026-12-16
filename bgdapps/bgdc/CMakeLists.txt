project(bgdc)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/${TARGET}/bin/")

find_package(ZLIB REQUIRED)

if (LIBRARY_BUILD_TYPE STREQUAL "STATIC")
    file(GLOB MODULE_HEADERS "${CMAKE_SOURCE_DIR}/bgdmodules/*")
    list(FILTER MODULE_HEADERS EXCLUDE REGEX "/(unified|libmod_example)$")

    find_package(SDL2 REQUIRED)
    find_package(SDL2_mixer REQUIRED)
    find_package(SDL2_image REQUIRED)
    if(USE_SDL2_GPU)
        find_package(SDL_GPU REQUIRED)
    endif()

    include_directories(${SDL2_INCLUDE_DIR} ${SDL2_INCLUDE_DIRS} ${SDL_GPU_INCLUDE_DIR} ${SDLMIXER_INCLUDE_DIRS} ${SDL2_mixer_INCLUDE_DIRS} ${SDL2_image_INCLUDE_DIRS} ${CMAKE_SOURCE_DIR}/bgdapps/bgdrtm ${CMAKE_SOURCE_DIR}/bgdcore/include ${CMAKE_BINARY_DIR}/bgdcore/include ${MODULE_HEADERS})
endif()

add_definitions(-D__BGDC__ -DVERSION="2.0.0" ${extra_cflags})
add_definitions(${EXTRA_CFLAGS})
# generador de proyectos de C (`bgdc -t c --project`): ver c_project.c
add_definitions(-DBGDC_TEMPLATES_SRC="${CMAKE_SOURCE_DIR}/bgdapps/bgdc/templates"
                -DBGDC_BGDCORE_SRC_INC="${CMAKE_SOURCE_DIR}/bgdcore/include"
                -DBGDC_BGDCORE_BIN_INC="${CMAKE_BINARY_DIR}/bgdcore/include")

include_directories(${CMAKE_SOURCE_DIR}/bgdapps/include ${CMAKE_SOURCE_DIR}/bgdapps/bgdc ${CMAKE_SOURCE_DIR}/bgdcore/include ${INCLUDE_DIRECTORIES})

file(GLOB SOURCES
     "${CMAKE_SOURCE_DIR}/bgdapps/bgdc/*.c"
     "${CMAKE_SOURCE_DIR}/bgdapps/common/*.c"
     )

if(MINGW)
   set(SOURCES ${SOURCES} bgdc.rc)
endif()

add_executable(bgdc ${SOURCES})
target_link_libraries(bgdc -lz -lm ${extra_libs})

# Descripciones de modulos para `bgdc -t c` (.bgdn): se copian a <bin>/bgdn/ junto a bgdc (BGDN_PATH las sustituye si se define).
file(GLOB BGDN_FILES "${CMAKE_SOURCE_DIR}/bgdmodules/*/*.bgdn")
set(BGDN_DEST "$<TARGET_FILE_DIR:bgdc>/bgdn")
set(BGDN_COPY_CMDS "")
foreach(_f ${BGDN_FILES})
    get_filename_component(_n ${_f} NAME)
    list(APPEND BGDN_COPY_CMDS COMMAND ${CMAKE_COMMAND} -E copy_if_different ${_f} ${BGDN_DEST}/${_n})
endforeach()
add_custom_target(bgdn_files ALL COMMAND ${CMAKE_COMMAND} -E make_directory ${BGDN_DEST} ${BGDN_COPY_CMDS} COMMENT "copiando .bgdn a bgdn/")

# Plantillas de proyecto (`bgdc -t c --project`): se copian a <bin>/templates/ junto a bgdc (BGDC_TEMPLATES las sustituye si se define).
file(GLOB BGDC_TEMPLATE_FILES "${CMAKE_SOURCE_DIR}/bgdapps/bgdc/templates/*")
set(BGDC_TPL_DEST "$<TARGET_FILE_DIR:bgdc>/templates")
set(BGDC_TPL_COPY_CMDS "")
foreach(_f ${BGDC_TEMPLATE_FILES})
    get_filename_component(_n ${_f} NAME)
    list(APPEND BGDC_TPL_COPY_CMDS COMMAND ${CMAKE_COMMAND} -E copy_if_different ${_f} ${BGDC_TPL_DEST}/${_n})
endforeach()
add_custom_target(bgdc_templates ALL COMMAND ${CMAKE_COMMAND} -E make_directory ${BGDC_TPL_DEST} ${BGDC_TPL_COPY_CMDS} COMMENT "copiando plantillas de proyecto a templates/")
