/*
 * libbgdcore - utilidades de texto de BennuGD (SUBSTR, FIND, RFIND, UCASE, LCASE, STRIP, FORMAT, CASECMP, PAD, TOK).
 * Trabajan con cadenas C. Las que devuelven una cadena la reservan con malloc: liberar con free. Mayusculas y minusculas
 * usan las tablas de bgdcore/xctype.h (requieren bgc_init() o bgc_ctype_init()).
 */
#ifndef BGDCORE_TEXT_H
#define BGDCORE_TEXT_H

#include <stdint.h>
#include <bgdcore/export.h>

BGC_BEGIN_DECLS

/* SUBSTR: `first` negativo cuenta desde el final; `len` negativo = hasta `len`+1 caracteres antes del final.
 * Fuera de rango devuelve "" (nunca NULL salvo falta de memoria). */
BGC_API char *bgc_text_substr(const char *s, int first, int len);

/* FIND / RFIND: posicion de `needle` o -1. FIND empieza en `first` (negativo: desde el final); RFIND, `first` contado desde
 * el final (negativo: desde el principio). */
BGC_API int64_t bgc_text_find(const char *s, const char *needle, int first);
BGC_API int64_t bgc_text_rfind(const char *s, const char *needle, int first);

BGC_API char *bgc_text_upper(const char *s);
BGC_API char *bgc_text_lower(const char *s);

/* STRIP: sin espacios, tabuladores ni saltos de linea al principio y al final. */
BGC_API char *bgc_text_strip(const char *s);

/* FORMAT: `dec` decimales (-1 = los de %f), `point` como separador decimal y `thousands` (0 = ninguno) cada tres cifras. */
BGC_API char *bgc_text_format(double number, int dec, char point, char thousands);

/* Compara sin distinguir mayusculas: como strcmp. */
BGC_API int bgc_text_casecmp(const char *a, const char *b);

/* PAD: rellena con espacios hasta `total` caracteres; align 0 = a la izquierda del texto (texto a la derecha), 1 = a la derecha. */
BGC_API char *bgc_text_pad(const char *s, int total, int align);

/* TOK, como strtok: con `s` != NULL empieza una cadena nueva (la copia); con NULL sigue con la anterior. Devuelve el
 * siguiente trozo o NULL; el puntero vale hasta la siguiente llamada. No es reentrante. */
BGC_API const char *bgc_text_tok(const char *s, const char *delimiters);

BGC_END_DECLS

#endif
