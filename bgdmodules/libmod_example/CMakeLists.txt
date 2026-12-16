# Modulo de EJEMPLO para terceros: no va dentro de libbgdmod, se compila como libmod3_example.so aparte.
# Usa solo la interfaz publica (politica de ABI BGD_ABI_COMPATIBLE); ver docs/bgd3/CAPAS.md.
project(mod_example)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/${TARGET}/bin/")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/${TARGET}/bin/")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/${TARGET}/bin/")

add_definitions(${EXTRA_CFLAGS})
include_directories(${CMAKE_SOURCE_DIR}/bgdapps/include ${CMAKE_SOURCE_DIR}/bgdapps/bgdrtm ${INCLUDE_DIRECTORIES})

add_library(mod_example ${LIBRARY_BUILD_TYPE} ${CMAKE_SOURCE_DIR}/bgdmodules/libmod_example/libmod_example.c)
target_link_libraries(mod_example -L${CMAKE_SOURCE_DIR}/bin bgdrtm)
