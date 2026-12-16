/*
 *  Cadenas con contador de referencias para el codigo nativo (`bgdc -t c`, docs/bgd3/NATIVE.md y docs/bgd3/CADENAS.md).
 *
 *  Una cadena BGD en nativo es un `const char *` guardado en un int64_t (0 = cadena vacia). Las que asigna este modulo llevan delante
 *  una cabecera de 8 bytes {contador, marca} dentro de su propio bloque, justo antes del texto; los literales del programa van en un bloque
 *  contiguo (bgc_nstr_pool) y son inmortales por estar en ese rango, sin cabecera.
 *  Mismo contrato que string_use / string_discard del interprete:
 *    - una cadena recien creada tiene contador 0; quien la guarda o la deja en la pila la "usa" (+1) y quien la suelta la "descarta" (-1);
 *    - descartar una cadena de contador 0 no hace nada; al llegar a 0 tras descartar, se libera;
 *    - el contador satura en 0xFFFFFFFF: la cadena pasa a inmortal (nunca se libera).
 *  use/discard ignoran NULL, los enteros pequenos y todo lo que no lleve la marca en la cabecera. No hay mas validacion: un puntero ajeno o colgante
 *  es un error del programa. No es seguro entre hilos.
 */
#ifndef BGDCORE_NSTRING_H
#define BGDCORE_NSTRING_H

#include <stddef.h>
#include <stdint.h>
#include <bgdcore/export.h>

BGC_BEGIN_DECLS

#define BGC_NSTR_IMMORTAL  0xFFFFFFFFu
#define BGC_NSTR_MAGIC     0x4E535452u            /* "NSTR" */

typedef struct bgc_nstr_hdr { uint32_t rc; uint32_t magic; } bgc_nstr_hdr;

/* Reserva una cadena de `len` caracteres (mas el 0 final, que ya esta puesto; el resto sin inicializar). Contador 0. Si no hay memoria termina el programa. */
BGC_API char *bgc_nstr_alloc(size_t len);
BGC_API char *bgc_nstr_dup(const char *s);                 /* copia (NULL = "") */
BGC_API char *bgc_nstr_dupn(const char *s, size_t n);      /* copia los n primeros caracteres */
BGC_API char *bgc_nstr_cat(const char *a, const char *b);  /* a + b (NULL = "") */
/* Adopta un texto reservado con malloc (lo copia y lo libera): para lo que devuelven las funciones de bgdcore/text.h. NULL -> NULL. */
BGC_API char *bgc_nstr_adopt(char *malloced);

BGC_API void bgc_nstr_use(int64_t id);
BGC_API void bgc_nstr_discard(int64_t id);

/* Registra el bloque contiguo con todos los literales del programa: cualquier puntero dentro de el es inmortal (sin cabecera ni contador). */
BGC_API void bgc_nstr_pool(const char *start, size_t size);

BGC_API int      bgc_nstr_valid(const void *p);            /* 1 si es un literal del bloque o una cadena asignada aqui */
BGC_API uint32_t bgc_nstr_refs(const void *p);             /* contador (0 si no es valida) */
BGC_API int64_t  bgc_nstr_live(void);                      /* cadenas reservadas y aun sin liberar */

BGC_END_DECLS

#endif
