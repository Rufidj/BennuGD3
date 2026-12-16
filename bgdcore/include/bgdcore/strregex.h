/*
 * libbgdcore - busqueda, sustitucion y troceado de cadenas con expresiones regulares (REGEX, REGEX_REPLACE, SPLIT, JOIN).
 * Se apoyan en el motor de regex.h. Los resultados son cadenas C: el que llama decide como guardarlas.
 *
 * Behaviour matches BGD2, including one quirk: bgc_regex_search passes
 * BGC_RE_SYNTAX_POSIX_MINIMAL_EXTENDED | BGC_REG_ICASE as the *syntax*. ICASE is not a syntax bit, so in practice
 * it makes + and ? need a backslash (a bare "+" is literal) and case is not ignored. Groups are written \( \).
 */
#ifndef BGDCORE_STRREGEX_H
#define BGDCORE_STRREGEX_H

#include <stdint.h>
#include <bgdcore/export.h>

#ifdef __cplusplus
extern "C" {
#endif

#define BGC_REGEX_MAX_GROUPS 16

/* Grupos de una coincidencia: [start[i], end[i]) son posiciones en la cadena. count = 0 si no hubo coincidencia. */
typedef struct bgc_regex_groups {
    int count;
    int start[BGC_REGEX_MAX_GROUPS];
    int end[BGC_REGEX_MAX_GROUPS];
} bgc_regex_groups;

/* Posicion de la primera coincidencia (o -1). `groups` puede ser NULL. */
BGC_API int bgc_regex_search(const char *pattern, const char *str, bgc_regex_groups *groups);

/* Cadena nueva (malloc; liberar con free) con cada coincidencia sustituida por `rep`. NULL solo si no hay memoria.
 * `first` (puede ser NULL) recibe los grupos de la primera coincidencia. */
BGC_API char *bgc_regex_replace(const char *pattern, const char *str, const char *rep, bgc_regex_groups *first);

/* Trozo de una cadena: [start, start+len) */
typedef struct bgc_regex_piece {
    int start;
    int len;
} bgc_regex_piece;

/* Trocea `str` usando las coincidencias del patron como separador. Rellena hasta `max` trozos y devuelve cuantos. */
BGC_API int bgc_regex_split(const char *pattern, const char *str, bgc_regex_piece *out, int max);

/* Une `count` cadenas con `sep`. Cadena nueva (malloc; liberar con free). */
BGC_API char *bgc_regex_join(const char *sep, const char *const *items, int64_t count);

#ifdef __cplusplus
}
#endif

#endif
