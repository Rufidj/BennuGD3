/*
 * libbgdcore - macros de exportacion de simbolos.
 *
 *   BGC_STATIC     definido al enlazar/compilar la libreria estatica
 *   BGC_BUILDING   definido solo al compilar la propia libreria
 */
#ifndef BGDCORE_EXPORT_H
#define BGDCORE_EXPORT_H

#if defined(BGC_STATIC)
#  define BGC_API
#elif defined(_WIN32) || defined(__CYGWIN__)
#  ifdef BGC_BUILDING
#    define BGC_API __declspec(dllexport)
#  else
#    define BGC_API __declspec(dllimport)
#  endif
#elif defined(__GNUC__) && __GNUC__ >= 4
#  define BGC_API __attribute__((visibility("default")))
#else
#  define BGC_API
#endif

#ifdef __cplusplus
#  define BGC_BEGIN_DECLS extern "C" {
#  define BGC_END_DECLS   }
#else
#  define BGC_BEGIN_DECLS
#  define BGC_END_DECLS
#endif

/* extensiones usadas en cabeceras publicas (uniones anonimas): que no estorben a un programa compilado con -pedantic */
#if defined(__GNUC__)
#  define BGC_EXTENSION __extension__
#else
#  define BGC_EXTENSION
#endif

/* static assert portable a C99 (algunas toolchains de consola no traen _Static_assert) */
#define BGC_STATIC_ASSERT(cond, name) typedef char bgc_static_assert_##name[(cond) ? 1 : -1]

#endif
