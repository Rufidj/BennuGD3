# Accesos alineados a la memoria del programa

BGD no alinea las variables: en un `STRUCT` o en las privadas de un proceso un `BYTE` seguido de un `STRING` (o un `INT`) deja el hueco de 64 bits en un
desplazamiento impar. El interprete lo tolera en x86, pero desreferenciar `int64_t *` / `uint16_t *` sobre esa direccion es comportamiento indefinido en C
(UBSan: `-fsanitize=alignment`) y puede fallar en arquitecturas estrictas.

- **Tipos sin alinear** (`bgdcore/native.h`): `bgdn_i64`, `bgdn_u64`, `bgdn_i32`, `bgdn_u32`, `bgdn_i16`, `bgdn_u16` (`aligned(1)`; en x86 siguen siendo una instruccion).
  El core (`native.h`, `native_compat.h`: fijar cadenas, soltar/usar cadenas de las variables, `COPY_STRUCT`) ya los usa.
- **Plantillas `.bgdn`**: `scripts/bgd3/native/unalign_bgdn.py fichero.bgdn` convierte las desreferencias de punteros del programa (`( int64_t * )( intptr_t )`,
  `( int64_t * )( bgdn_glo ...`, parametros `slot`/`arr`/`args`/`out`/`reg`). `--check` solo cuenta los cambios.
- **Backend C** (`bgdapps/bgdc/c_backend.c`): emite esos tipos en los accesos a variables. El C generado se compila además con `-fwrapv`
  (los enteros de BGD dan la vuelta; el desbordamiento con signo de C sería indefinido).
- **Comprobacion**: `scripts/bgd3/native/ubsan.sh <dir> [prg...]` compila el C con `-fsanitize=alignment,undefined -fwrapv` y compara con `bgd3i`; test dedicado `tests/x02_align.prg`
  (structs con `BYTE` + `STRING` + `WORD`, arrays de structs, copias).
