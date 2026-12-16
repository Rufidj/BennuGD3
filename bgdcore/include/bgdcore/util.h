/*
 * libbgdcore - utilidades sueltas de BennuGD (RAND, MEMSETW/I, MEMORY_FREE/TOTAL). Las de caracteres estan en
 * <bgdcore/xctype.h> (BGC_ISALNUM, BGC_TOUPPER...) y las de color en <bgdcore/gfx/base.h> (BGC_BGDCOLOR...).
 */
#ifndef BGDCORE_UTIL_H
#define BGDCORE_UTIL_H

#include <stddef.h>
#include <stdint.h>
#include <bgdcore/export.h>

BGC_BEGIN_DECLS

BGC_API void    bgc_rand_seed(int64_t seed);                  /* RAND_SEED (srand) */
BGC_API int64_t bgc_rand_range(int64_t a, int64_t b);         /* RAND: entero en [min,max] (usa rand() de C) */

BGC_API void bgc_mem_set16(void *dst, uint16_t value, size_t count);   /* count en elementos, no en bytes */
BGC_API void bgc_mem_set32(void *dst, uint32_t value, size_t count);
BGC_API void bgc_mem_set64(void *dst, uint64_t value, size_t count);

/* Memoria fisica en bytes. 0 si la plataforma no lo informa; -1 si falla la consulta. */
BGC_API int64_t bgc_memory_free(void);
BGC_API int64_t bgc_memory_total(void);

BGC_END_DECLS

#endif
