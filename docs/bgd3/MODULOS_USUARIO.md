# MODULOS_USUARIO - módulos propios (C clásico, con o sin librería externa)

Un módulo de usuario tiene dos caras que dan el mismo resultado:

* **DCB (bgd3i)**: una `libmod3_x.so` con `functions_exports` (plantilla: `bgdmodules/libmod_example`); `import "libmod_x"`
  (el nombre del `import` es lógico: BGD3 carga el fichero `libmod3_x`).
* **C nativo (`bgd3c -t c`)**: un `libmod_x.bgdn` junto al módulo (o en `BGDN_PATH`) que dice cómo traducir cada llamada y qué hace falta para compilar.

Tutorial completo (DCB, C con cmake/make/gcc y Windows con wine): `examples/24-user-module/` (empieza por su `README.md`);
lo prueba `scripts/bgd3/native/modulo_usuario.sh`.
Trae una librería externa propia (`extlib/`), funciones con doubles, cadenas, y variables global y local del módulo.

## Dónde busca bgd3c el .bgdn

Para cada `import` busca `<nombre>.bgdn`, `<nombre>/<nombre>.bgdn` y `<nombre>.wrap.bgdn` en: carpeta del programa, carpetas de `-i`,
`BGDN_PATH` (separadas por `:`; sustituye a la ruta por defecto) o `<bgd3c>/bgdn`. Un .bgdn no se lee dos veces.
Las directivas solo cuentan si el módulo está importado.

## Formato del manifiesto

`FUNCION FIRMA : expresión C`, con `$0..` argumentos, `$s0` cadena como `const char *`, `$glo(var)` / `$loc(var)` desplazamientos de
variables globales/locales del módulo; `@helper nombre` ... `@end` para funciones auxiliares; `@include <cab.h>` (cabecera en el .c);
`@init/@fini/@oncreate/...` (ver `NATIVE.md`). Firma: una letra por parámetro (`D` double, `S` cadena, ...; `-` sin parámetros).

## Directivas de construcción

Forma: `@tipo[plataformas] valor   # comentario`. Rutas relativas son relativas a la carpeta del .bgdn; `${DIR}` la expande.

| directiva | CMake / flags |
|---|---|
| `@source f.c` | se compila con el programa |
| `@includedir d` | `-I` |
| `@libdir d` / `@lib x` / `@staticlib f.a` | `-L` / `-lx` / ruta de la librería |
| `@define N[=V]` | `-DN=V` |
| `@cflags` / `@ldflags` | flags tal cual |
| `@pkgconfig nombre` | `pkg-config --cflags --libs` |
| `@framework X` / `@frameworkdir d` | macOS |
| `@include[plat] <cab.h>` | cabecera con guarda `#if` solo en esas plataformas |

Plataformas: `linux windows macos ios android switch ps3 bsd`; alias `unix`, `posix`, `mingw/win32/win`, `mac/osx/darwin`; negación `[!windows]`;
varias separadas por comas: `[linux,android]`.

El CMake generado las aplica según `BGDN_PLATFORM`; el `Makefile` y la línea de gcc de `README-build.txt` las reciben ya resueltas para la plataforma elegida.

## Escribir el lado DCB

Copia `bgdmodules/libmod_example`; exporta `FUNC("NOMBRE","FIRMA",TIPO,fn)` con ABI `int64_t fn(INSTANCE *my, int64_t *params)`
(`D(i)` / `RET_D` para doubles, `string_get/string_new/string_discard` para cadenas). Variables del módulo: `globals_def`/`locals_def`
y `globals_fixup`/`locals_fixup` (ver `libmod_vec2.c`); en el .bgdn se leen con `$glo()`/`$loc()`.
