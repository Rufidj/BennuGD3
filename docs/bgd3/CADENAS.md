# Cadenas con contador de referencias en el C nativo

Misma disciplina que el intérprete (`string_use` / `string_discard` en `bgdapps/bgdrtm/interpreter.c` y `instance.c`): el backend de `bgd3c -t c`
emite las mismas operaciones de contador que ejecuta el intérprete, porque sabe qué reserva y qué suelta cada mnemónico.

## Representación (`bgdcore/nstring.h`, `src/base/nstring.c`)
- Una cadena es un `const char *` en un `int64_t`; 0 = cadena vacía.
- Las asignadas por `bgc_nstr_*` llevan antes una cabecera de 8 bytes `{contador, marca}`.
- **Literales** del programa: todos en un único bloque contiguo `bgdn_strpool` (registrado con `bgc_nstr_pool`); son inmortales por estar en ese rango, sin cabecera ni contador; `bgdn_str[]` apunta dentro del bloque.
- Contador de 32 bits **saturante**: al llegar a `0xFFFFFFFF` la cadena queda inmortal.
- Contrato del intérprete: nace con contador 0; quien la guarda la «usa» (+1), quien la suelta la «descarta» (-1); descartar con contador 0 no hace nada; al bajar a 0 se libera.
- **Sin validación de punteros**: `use`/`discard` ignoran `NULL`, enteros < 4096, desalineados, el bloque de literales y lo que no lleve la marca en la cabecera (que está dentro de nuestro propio bloque, antes del texto). Un puntero ajeno o colgante es un error del programa. No es seguro entre hilos.

## Dónde se cuenta (backend)
| Mnemónico | Operación |
|---|---|
| GET (local, privada, pública, global, remota), PTR | `use` del valor leído |
| POP | `discard` |
| LET / LETNP | `discard` del valor anterior de la variable (la referencia de la pila pasa a la variable) |
| ADD, VARADD | cadena nueva `use`; `discard` de los dos operandos |
| EQ NE GT LT GTE LTE | `discard` de los dos operandos |
| INT2STR, FLOAT2STR, DOUBLE2STR, CHR2STR, POINTER2STR, A2STR | cadena nueva ya `use`d |
| STR2INT, STR2DOUBLE, STR2FLOAT, STR2CHR, STR2POINTER, STRI2CHR, STR2CHARNUL | `discard` de la cadena consumida |
| SWITCH / CASE / CASE_R de cadenas | la del SWITCH la guarda el proceso (`pd->sws`); los CASE descartan la suya |
| COPY_ARRAY / COPY_ARRAY_REPEAT | por elemento: `discard` destino, copia, `use` |
| COPY_STRUCT | `bgdn_copytype` (`native_compat.h`): por campo `TYPE_STRING` |
| SYSCALL con plantilla (`.bgdn`) | `use` del resultado cadena y `discard` de los parámetros `S`; los `@wrap` copiados de los módulos ya lo hacen ellos |
| Crear proceso | los literales de las variables son inmortales (rango); los parámetros pasan su referencia a la privada |
| Destruir proceso (`bgdn__free_user`) | `discard` de todas las cadenas locales, privadas y públicas y del `SWITCH` en curso |
| CLONE | `use` de todas las cadenas del duplicado |

Las funciones de `bgdcore/text.h` devuelven texto de `malloc`: se pasa por `bgc_nstr_adopt` (copia y libera). `string_concat` de los módulos copiados libera la
cadena vieja si nadie la usa (en BGD modificaba en sitio).

## Convención de los módulos
Una función de módulo que **devuelve** una cadena debe hacer `string_use` del resultado y una que **recibe** cadenas las `string_discard`.

## Comprobación
- `ctest`: `bgdcore.nstring` (contador, saturación, literales, valores ajenos, cadenas grandes). `s14_strmem.prg`: 20 000 vueltas con concatenaciones, conversiones,
  structs, arrays, switch, procesos con parámetros y funciones que devuelven cadenas: igual que `bgd3i`, **6 cadenas vivas** al final tanto con 2 000 como con 40 000 vueltas
  (`BGDN_STRSTATS=1 ./programa` imprime las vivas) y limpio con ASan.

## Decisiones y límites
- `ALLOC`/`CALLOC`/`REALLOC`/`FREE` del lenguaje tienen **paridad con BGD2**: `ALLOC` = `malloc` (sin inicializar), `CALLOC` = `calloc` (a cero), `REALLOC` = `realloc` (conserva el prefijo y no pone a cero lo nuevo; `REALLOC(NULL, n)` = `ALLOC`). No se añade cabecera de tamaño ni se rellena a cero: un programa que lea memoria sin escribirla ya era incorrecto en BGD2. Test: `scripts/bgd3/native/tests/x01_mem.prg` (igual en `bgd3i`, nativo y BGD2).
- Hilos: la carga asíncrona no toca cadenas; si un módulo lo hiciera, haría falta un cerrojo.
