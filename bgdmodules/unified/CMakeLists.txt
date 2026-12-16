# libbgdmod: los modulos propios del interprete en una sola libreria (ver BGD_UNIFIED_TARGETS en el CMakeLists raiz).
# `import` y los .dcb no cambian: el cargador (bgdapps/include/loadlib.h) busca aqui esos modulos por su nombre de siempre.
project(bgdmod C)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/${TARGET}/bin/")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/${TARGET}/bin/")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/${TARGET}/bin/")

add_library(bgdmod SHARED bgdmod.c)
target_include_directories(bgdmod PRIVATE ${CMAKE_SOURCE_DIR}/bgdapps/include)
# enlazar directamente las librerias de objetos incluye sus objetos y arrastra sus dependencias externas
target_link_libraries(bgdmod PRIVATE ${BGD_UNIFIED_TARGETS})
