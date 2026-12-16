# Herramientas de diagnóstico

Rescatadas del scratchpad (`/tmp` es un ramdisk). En este equipo no hay `perf` y `valgrind` no funciona.

| Fichero | Para qué | Cómo |
|---|---|---|
| `pila_al_caer.c` | pila al recibir SIGSEGV/SIGABRT (los volcados están desactivados) | `gcc -shared -fPIC -O1 pila_al_caer.c -o abrt.so`; `LD_PRELOAD=$PWD/abrt.so ./programa`; direcciones con `addr2line -f -e` |
| `perfil_muestreo.c` + `perfil_informe.py` | perfil por muestreo | `gcc -shared -fPIC -O2 perfil_muestreo.c -o prof.so`; `PROF_OUT=x.prof LD_PRELOAD=$PWD/prof.so ./programa`; `python3 -I perfil_informe.py x.prof` |
| `fuzz_regex_msan.c` | patrones al azar contra el `regex` del core, bajo MemorySanitizer | `clang -g -O1 -std=gnu99 -D_GNU_SOURCE -fsanitize=memory -I../../../bgdcore/include -I<config> fuzz_regex_msan.c ../../../bgdcore/src/base/regex.c`; argumento: semilla |
| `banco_dcb_virtual.sh` | `.dcb` en BGD2 frente a bgd3, pantalla virtual | ver cabecera (probado como sintaxis tras copiarlo) |
| `probar_matamarcianos.sh` | teclado, ratón y título del ejemplo en C | ver cabecera |

La comparación BGD2 frente a C está en `../bench/compare.sh`; las capturas de los ejemplos en `../shots_examples.sh`.
