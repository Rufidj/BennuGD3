# bgd2x_module( <x> WRAPPERS <envoltorios.c> SOURCES <otros .c> [INCLUDES ...] [LIBS ...] [DEFS ...] )
#   mod_<x>   (libmod3_<x>, para bgd3i) y <x>native (libnative, para bgd3c -t c). El .bgdn del modulo esta en su carpeta (los
#   .bgdn se recogen al configurar); si cambian sus funciones, regenerarlo con gen_native_wrap.py (lo hace tambien el build).
set(BGD2X_DIR ${CMAKE_CURRENT_LIST_DIR})
find_package(Python3 COMPONENTS Interpreter REQUIRED)
function(bgd2x_module x)
    cmake_parse_arguments(A "" "WRAPPERS" "SOURCES;INCLUDES;LIBS;DEFS" ${ARGN})
    set(dir ${CMAKE_CURRENT_SOURCE_DIR})
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/${TARGET}/bin/")
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/${TARGET}/bin/")
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/${TARGET}/bin/")
    set(inc ${BGD2X_DIR} ${dir} ${CMAKE_SOURCE_DIR}/bgdcore/include ${A_INCLUDES} ${INCLUDE_DIRECTORIES})

    add_library(mod_${x} SHARED ${A_WRAPPERS} ${A_SOURCES})
    target_include_directories(mod_${x} PRIVATE ${inc} ${CMAKE_SOURCE_DIR}/bgdapps/include ${CMAKE_SOURCE_DIR}/bgdapps/bgdrtm)
    target_compile_definitions(mod_${x} PRIVATE ${A_DEFS})
    target_link_libraries(mod_${x} bgdrtm bgdcore ${A_LIBS})

    set(wrap ${CMAKE_CURRENT_BINARY_DIR}/libmod_${x}_native_wrap.c)
    file(GLOB exph ${dir}/*_exports.h)
    add_custom_command(OUTPUT ${wrap}
        COMMAND ${Python3_EXECUTABLE} ${BGD2X_DIR}/gen_native_wrap.py libmod_${x} ${exph} ${A_WRAPPERS} ${CMAKE_CURRENT_BINARY_DIR} ${x}native
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_CURRENT_BINARY_DIR}/libmod_${x}.bgdn ${dir}/libmod_${x}.bgdn
        DEPENDS ${BGD2X_DIR}/gen_native_wrap.py ${exph} ${A_WRAPPERS})
    add_library(${x}native SHARED ${wrap} ${A_SOURCES})
    target_include_directories(${x}native PRIVATE ${inc})
    target_compile_definitions(${x}native PRIVATE BGDN_NATIVE ${A_DEFS})
    target_link_libraries(${x}native bgdcore ${A_LIBS})
endfunction()
