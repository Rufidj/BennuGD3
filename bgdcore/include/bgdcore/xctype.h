/*
 * libbgdcore - clasificacion de caracteres (ISO-8859-1 / CP850) usada por el compilador y las funciones de texto.
 * Port de bgdapps/common/xctype.[ch] de BGD2; las tablas son identicas (test diferencial).
 * Hay que llamar a bgc_ctype_init() antes de usar las macros (bgc_init() lo hace).
 */
#ifndef BGDCORE_XCTYPE_H
#define BGDCORE_XCTYPE_H

#include <bgdcore/export.h>

BGC_BEGIN_DECLS

#define BGC_CTYPE_ALPHA      1
#define BGC_CTYPE_NUM        2
#define BGC_CTYPE_WORDCHAR   4
#define BGC_CTYPE_WORDFIRST  8
#define BGC_CTYPE_SPACE      16
#define BGC_CTYPE_XNUM       32
#define BGC_CTYPE_ALNUM      64

BGC_API extern char          bgc_c_type[256];
BGC_API extern unsigned char bgc_c_upper[256];
BGC_API extern unsigned char bgc_c_lower[256];
BGC_API extern unsigned char bgc_cp850_to_iso8859_1[256];
BGC_API extern unsigned char bgc_iso8859_1_to_cp850[256];

#define BGC_ISALPHA(c)      (bgc_c_type[(unsigned char)(c)] & BGC_CTYPE_ALPHA)
#define BGC_ISSPACE(c)      (bgc_c_type[(unsigned char)(c)] & BGC_CTYPE_SPACE)
#define BGC_ISNUM(c)        (bgc_c_type[(unsigned char)(c)] & BGC_CTYPE_NUM)
#define BGC_ISXNUM(c)       (bgc_c_type[(unsigned char)(c)] & BGC_CTYPE_XNUM)
#define BGC_ISWORDCHAR(c)   (bgc_c_type[(unsigned char)(c)] & BGC_CTYPE_WORDCHAR)
#define BGC_ISWORDFIRST(c)  (bgc_c_type[(unsigned char)(c)] & BGC_CTYPE_WORDFIRST)
#define BGC_ISALNUM(c)      (bgc_c_type[(unsigned char)(c)] & BGC_CTYPE_ALNUM)
#define BGC_TOUPPER(c)      (bgc_c_upper[(unsigned char)(c)])
#define BGC_TOLOWER(c)      (bgc_c_lower[(unsigned char)(c)])

/* Inicializa las tablas (idempotente). */
BGC_API void          bgc_ctype_init(void);
/* CP850 -> ISO-8859-1 de un caracter. */
BGC_API unsigned char bgc_cp850_to_latin1(unsigned char c);
/* UTF-8 -> ISO-8859-1. `out` debe tener outlen+1 bytes (se escribe un NUL final). Devuelve los bytes convertidos. */
BGC_API int           bgc_utf8_to_iso8859_1(unsigned char *in, int inlen, unsigned char *out, int outlen);

BGC_END_DECLS

#endif
