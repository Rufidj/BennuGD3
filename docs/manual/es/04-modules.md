# Módulos propios

Un módulo propio añade a BGDScript funciones escritas en C. Sirve para usar una biblioteca externa o para hacer en C una parte del programa.

## Qué hay que escribir

El programa interpretado y el nativo llegan a tu código por caminos distintos, así que el módulo tiene dos partes:

| Parte | Archivo | La usa |
|---|---|---|
| Tu código, en C corriente | `hello.c`, `hello.h` | las dos |
| El módulo | `libmod_hello.c`, que se compila como `libmod3_hello.so` (`.dll` en Windows) | `bgd3i` |
| El manifiesto | `libmod_hello.bgdn` | `bgd3c -t c` |

El programa escribe `import "libmod_hello";`. El nombre del `import` es el lógico: el archivo que se carga es `libmod3_hello`.

## Un módulo mínimo

### 1. Tu código

`hello.h`:

```c
#include <stdint.h>

int64_t hello_add( int64_t a, int64_t b );
int64_t hello_length( const char * s );
```

`hello.c`:

```c
#include <stdio.h>
#include "hello.h"

int64_t hello_add( int64_t a, int64_t b ) { return a + b; }
int64_t hello_length( const char * s ) { int64_t n = 0; while ( s[n] ) n++; return n; }
```

### 2. El módulo para bgd3i

`libmod_hello.c`:

```c
#include "bgddl.h"
#include "xstrings.h"
#include "hello.h"

BGD_ABI_EXPORT_COMPATIBLE

static int64_t mod_add( INSTANCE * my, int64_t * params ) {
    return hello_add( params[0], params[1] );
}

static int64_t mod_length( INSTANCE * my, int64_t * params ) {
    const char * s = ( const char * ) string_get( params[0] );
    int64_t n = hello_length( s ? s : "" );
    string_discard( params[0] );
    return n;
}

DLSYSFUNCS __bgdexport( libmod_hello, functions_exports )[] = {
    FUNC( "HELLO_ADD"   , "II", TYPE_INT, mod_add    ),
    FUNC( "HELLO_LENGTH", "S" , TYPE_INT, mod_length ),
    FUNC( 0             , 0   , 0       , 0          )
};
```

Todas las funciones exportadas tienen la misma forma: reciben el proceso que llama (`my`) y los argumentos en `params`, y devuelven un `int64_t`.

Cada línea `FUNC` de la tabla dice el nombre en BGDScript (en mayúsculas), una letra por parámetro (`I` entero, `D` `double`, `S` *string*; `""` sin parámetros), el tipo que devuelve y la función de C.

Una *string* llega como un número: `string_get` da su texto y `string_discard` la libera cuando ya no se usa. Para devolver una se usa `string_new`.

Un `double` viaja dentro de un `int64_t`, sin convertir: para leer un argumento, `*(double *) &params[i]`, y para devolverlo, lo mismo con el resultado.

Un `float` (letra `F`) ocupa solo 4 de los 8 bytes. Para leerlo o devolverlo se usa **siempre** la macro `_STACK_FPTR`, que elige los 4 bytes correctos en cada plataforma:

```c
#include "arrange.h"   /* en bgdapps/include, como bgddl.h */

static int64_t mod_doble( INSTANCE * my, int64_t * params ) {
    float x = *_STACK_FPTR( float, &params[0] );   /* leer un float */
    int64_t r = 0;
    *_STACK_FPTR( float, &r ) = x * 2.0f;          /* devolver un float */
    return r;
}
```

No usar `*(float *) &params[i]`: en PC funciona, pero en PlayStation 3 (*big endian*) lee los otros 4 bytes y el valor llega como 0. Vale lo mismo para cualquier valor de menos de 8 bytes leído con un puntero; convertir el número (`(int) params[i]`) sí es correcto en todas. Esto solo afecta al módulo para `bgd3i`: en el programa nativo, el manifiesto entrega cada argumento ya con su tipo de C.

### 3. El manifiesto para código nativo

`libmod_hello.bgdn`:

```
@source     hello.c        # se compila con el programa
@includedir .
@include    "hello.h"

HELLO_ADD      II : hello_add( $0, $1 )
HELLO_LENGTH   S  : hello_length( $s0 )
```

Las líneas que empiezan con `@` dicen qué hace falta para compilar. Las demás dicen en qué expresión de C se convierte cada llamada.

### 4. El programa

`demo.prg`:

```bgd
import "libmod_misc";
import "libmod_hello";

process main()
begin
    say( hello_add( 2, 3 ) );
    say( hello_length( "BGD3" ) );
end
```

### 5. Compilar y ejecutar

`ROOT` es el árbol de BGD3 y `BIN` la carpeta donde está `bgd3c`.

Interpretado:

```sh
ROOT=$HOME/BennuGD3
BIN=$ROOT/build/linux-gnu/bin
export LD_LIBRARY_PATH=.:$BIN

gcc -O2 -fPIC -shared -DUSE_SDL2_GPU=1 -I$ROOT/bgdapps/include -I$ROOT/bgdapps/bgdrtm \
    -I$ROOT/bgdcore/include -I. libmod_hello.c hello.c -L$BIN -lbgd3rtm -o libmod3_hello.so

$BIN/bgd3c demo.prg -o demo.dcb3
$BIN/bgd3i demo.dcb3
```

Nativo:

```sh
$BIN/bgd3c -t c --project project demo.prg
cmake -S project -B project/build && cmake --build project/build
./project/build/demo
```

Las dos formas escriben:

```
5
4
```

## El manifiesto en detalle

### Funciones

Cada una se describe como `NOMBRE FIRMA : expresión en C`. La firma es la de la tabla `FUNC`, con `-` cuando no hay parámetros.

| En la expresión | Significa |
|---|---|
| `$0`, `$1`... | los argumentos |
| `$s0` | un argumento *string*, como `const char *` |
| `me` | el proceso que llama |
| `$glo(nombre)`, `$loc(nombre)` | dónde está una variable global o local del módulo |

Si una expresión no basta, se escribe una función auxiliar entre `@helper nombre` y `@end`.

### Compilación

| Directiva | Para qué |
|---|---|
| `@source f.c` | compilar `f.c` junto con el programa |
| `@includedir d` | carpeta de cabeceras |
| `@include <cab.h>` | cabecera que incluye el C generado |
| `@libdir d` | carpeta de bibliotecas |
| `@lib x`, `@staticlib f.a` | enlazar una biblioteca |
| `@define N=V` | definir un macro |
| `@cflags`, `@ldflags` | opciones del compilador y del enlazador |
| `@pkgconfig nombre` | opciones que da `pkg-config` |
| `@framework X`, `@frameworkdir d` | *frameworks* de macOS |

Las rutas relativas parten de la carpeta del `.bgdn`, que también puede escribirse como `${DIR}`.

Una directiva puede limitarse a unas plataformas: `@lib[unix] m`, `@libdir[!windows] extlib/lib`, `@lib[linux,android] x`. Las plataformas son `linux`, `windows`, `macos`, `ios`, `android`, `switch`, `ps3` y `bsd`, y `unix` agrupa las de tipo Unix.

### La vida del módulo

Un módulo que necesite preparar o liberar algo pone el código C entre una de estas líneas y `@end`: `@init` (arranque del programa), `@fini` (final), `@oncreate` y `@ondestroy` (se crea o se destruye un proceso), `@onexec` (un proceso se ejecuta). `@hook prioridad expresión()` llama a una función una vez por *frame*. Si el `@init` necesita que otro módulo ya esté inicializado, ver [Inicializar otro módulo antes](#inicializar-otro-módulo-antes).

Los argumentos van de `$0` a `$99`. Una función que devuelve una *string* devuelve `bgdn_str_dup( texto )`. Una función del módulo sin línea en el manifiesto detiene la compilación, que muestra su nombre y su firma. Los programas nativos no tienen depurador.

### Dónde se busca

Para cada `import`, `bgd3c` busca `nombre.bgdn`, `nombre/nombre.bgdn` y `nombre.wrap.bgdn` en la carpeta del programa, en las indicadas con `-i`, y en las de `BGDN_PATH` (separadas por `:`). Sin `BGDN_PATH`, en la carpeta `bgdn` que hay junto a `bgd3c`.

## Variables del módulo

Un módulo puede declarar variables globales y locales que el programa usa como las demás. Las declara en una cabecera de exportaciones y el intérprete las encuentra por su nombre:

```c
char * __bgdexport( libmod_vec2, globals_def ) = "STRUCT vec2_info\n INT calls = 0;\n END\n";
char * __bgdexport( libmod_vec2, locals_def )  = "INT vec2_hits = 0;\n";

DLVARFIXUP __bgdexport( libmod_vec2, globals_fixup )[] = { { "vec2_info.calls", NULL, -1, -1 }, { NULL, NULL, -1, -1 } };
DLVARFIXUP __bgdexport( libmod_vec2, locals_fixup )[]  = { { "vec2_hits", NULL, -1, -1 }, { NULL, NULL, -1, -1 } };
```

En el módulo se usan con `GLOINT64( libmod_vec2, 0 )` y `LOCINT64( libmod_vec2, my, 0 )` (cabecera `dlvaracc.h`), donde el número es la posición en la tabla *fixup*. En el manifiesto, una función auxiliar llega a ellas con `$glo()` y `$loc()`:

```
VEC2_HIT  -  : bgdn_vec2_hit( me )

@helper bgdn_vec2_hit
static inline int64_t bgdn_vec2_hit( bgc_instance * proc ) {
    *( int64_t * )( bgdn_glo + $glo(vec2_info.calls) ) += 1;
    return *( int64_t * )( ( uint8_t * )( proc )->h + $loc(vec2_hits) ) += 1;
}
@end
```

## Lo que puede usar una función del manifiesto

El cuerpo de una función del `.bgdn` es código en C que se coloca en el programa generado. Para él están estas ayudas de
`<bgdcore/native.h>`:

| Ayuda | Para qué |
|---|---|
| `const char *bgdn_sg(const void *p)` | Un argumento `string` como cadena de C: `NULL` pasa a ser `""` |
| `char *bgdn_str_dup(const char *a)` | La *string* que se devuelve, copiada de una cadena de C |
| `char *bgdn_str_take(char *m)` | La *string* que se devuelve, a partir de memoria obtenida con `malloc` (que libera) |
| `char *bgdn_strcat(const char *a, const char *b)` | Una *string* nueva, `a` seguida de `b` |
| `int bgdn_strcmp(const char *a, const char *b)` | `strcmp` que acepta `NULL` |
| `char *bgdn_itoa(int64_t n)`, `char *bgdn_utoa(uint64_t n)`, `char *bgdn_ftoa(double n)` | Un número como *string*, escrito como lo escribe BGDScript |
| `char *bgdn_chr2str(int64_t c)` | La *string* de un carácter |
| `char *bgdn_ptoa(int64_t p)`, `int64_t bgdn_atop(const char *s)` | Un puntero como 16 cifras hexadecimales, y al revés |
| `bgdn_use(x)`, `bgdn_discard(x)` | Conservar una *string* que se guarda en algún sitio, y soltarla |
| `void bgdn_fatal(const char *m)` | Termina el programa con un error de ejecución |
| `double bgdn_dbl(int64_t b)`, `int64_t bgdn_bits(double d)` | Un `double` transportado en un entero de 64 bits |
| `float bgdn_f(int64_t b)`, `int64_t bgdn_fb(float f)` | Un `float` transportado en un entero de 64 bits |
| `bgdn_i64`, `bgdn_u64`, `bgdn_i32`, `bgdn_u32`, `bgdn_i16`, `bgdn_u16` | Tipos enteros para leer y escribir variables del programa, que pueden no estar alineadas |
| `bgc_ld_double(p)`, `bgc_ld_float(p)`, `bgc_st_double(p, d)`, `bgc_st_float(p, f)` | Leer y escribir un `double` o un `float` del programa a través de un puntero, que puede no estar alineado: en PlayStation 3 `*(double *) p` detiene el programa (`<bgdcore/unaligned.h>`, que `native.h` ya incluye) |

## Leer y escribir un `STRUCT` del programa

Una función de un módulo puede recibir un `STRUCT` o `TYPE` del programa por su dirección (`&e`) y trabajar con sus campos. Dos reglas:

1. **El struct de C va sin huecos.** En BGDScript cada campo empieza donde termina el anterior. C deja huecos para alinear los campos, así que su struct se declara con `__attribute__(( packed ))`. Hace falta en todas las plataformas: sin él, C lee los campos en otras posiciones y obtiene valores equivocados.
2. **Un `double` o un `float` se lee y se escribe con `bgc_ld_double`, `bgc_ld_float`, `bgc_st_double` y `bgc_st_float`**, de `<bgdcore/unaligned.h>`. Sin huecos, un campo puede estar en cualquier dirección, y una PlayStation 3 detiene el programa al leer o escribir un decimal en una dirección que no es múltiplo de 4.

`packed` es del compilador de C. En BGDScript no hay que escribir nada: todos los `STRUCT` ya son así. Solo se usa en los structs que se comparten con el programa; los que el módulo usa por su cuenta se declaran como siempre.

Posiciones de los campos del ejemplo de abajo:

| Campo | BGDScript | C con `packed` | C sin `packed` |
|---|---|---|---|
| `byte kind` | 0 | 0 | 0 |
| `double speed` | 1 | 1 | 8 |
| `float angle` | 9 | 9 | 16 |
| `float path[3]` | 13 | 13 | 20 |
| Tamaño | 29 | 29 | 40 |

El tipo de C de cada campo:

| BGDScript | C |
|---|---|
| `byte` | `uint8_t` |
| `int8` | `int8_t` |
| `short`, `int16` | `int16_t` |
| `word`, `uint16` | `uint16_t` |
| `int32` | `int32_t` |
| `dword`, `uint32` | `uint32_t` |
| `int`, `int64` | `int64_t` |
| `uint64` | `uint64_t` |
| `float` | `float` |
| `double` | `double` |

Un array tiene un elemento más que el número entre corchetes: `float path[3]` en BGDScript es `float path[4]` en C. Un campo `string` no es un texto de C: la *string* se pasa a la función como un argumento propio.

### Ejemplo completo

`enemy.h`:

```c
#ifndef ENEMY_H
#define ENEMY_H
#include <stdint.h>

/* Los mismos campos que t_enemy en BGDScript, en el mismo orden */
typedef struct __attribute__(( packed )) {
    uint8_t kind;
    double  speed;
    float   angle;
    float   path[4];
} t_enemy;

void  enemy_faster( void * p );
float enemy_path_length( void * p );
#endif
```

`enemy.c`:

```c
#include <stddef.h>
#include <stdlib.h>
#include <bgdcore/unaligned.h>
#include "enemy.h"

/* Una funcion de biblioteca que lee el array directamente */
static float sum( const float * v, int n ) {
    float r = 0;
    for ( int i = 0; i < n; i++ ) r += v[i];
    return r;
}

void enemy_faster( void * p ) {
    uint8_t * e = p;
    uint8_t * speed = e + offsetof( t_enemy, speed );
    uint8_t * angle = e + offsetof( t_enemy, angle );

    ( (t_enemy *) p )->kind = 2;                              /* enteros: directamente */
    bgc_st_double( speed, bgc_ld_double( speed ) * 2.0 );     /* DOUBLE */
    bgc_st_float( angle, bgc_ld_float( angle ) + 90.0f );     /* FLOAT */
}

float enemy_path_length( void * p ) {
    float * copy;
    float * v = bgc_float_array( (float *)( (uint8_t *) p + offsetof( t_enemy, path ) ), 4, &copy );
    float r = v ? sum( v, 4 ) : 0;                            /* NULL: sin memoria */
    free( copy );
    return r;
}
```

`libmod_enemy.c`:

```c
#include "bgddl.h"
#include "arrange.h"
#include "enemy.h"

BGD_ABI_EXPORT_COMPATIBLE

static int64_t mod_faster( INSTANCE * my, int64_t * params ) {
    enemy_faster( (void *)(intptr_t) params[0] );
    return 0;
}

static int64_t mod_path_length( INSTANCE * my, int64_t * params ) {
    int64_t r = 0;
    *_STACK_FPTR( float, &r ) = enemy_path_length( (void *)(intptr_t) params[0] );
    return r;
}

DLSYSFUNCS __bgdexport( libmod_enemy, functions_exports )[] = {
    FUNC( "ENEMY_FASTER"     , "P", TYPE_INT  , mod_faster      ),
    FUNC( "ENEMY_PATH_LENGTH", "P", TYPE_FLOAT, mod_path_length ),
    FUNC( 0                  , 0  , 0         , 0               )
};
```

`libmod_enemy.bgdn`:

```
@source     enemy.c
@includedir .
@include    "enemy.h"

ENEMY_FASTER       P : ( enemy_faster( (void *)(intptr_t) $0 ), 0 )
ENEMY_PATH_LENGTH  P : enemy_path_length( (void *)(intptr_t) $0 )
```

`demo.prg`:

```bgd
import "libmod_misc";
import "libmod_enemy";

type t_enemy
    byte kind;        // posicion 0
    double speed;     // posicion 1
    float angle;      // posicion 9
    float path[3];    // posicion 13: 4 elementos
end

process main()
private
    t_enemy e;
    int i;
begin
    e.kind = 1; e.speed = 1.5; e.angle = 45;
    for ( i = 0; i < 4; i++ ) e.path[i] = i + 0.5; end

    enemy_faster( &e );
    say( sizeof( t_enemy ) + " " + e.kind + " " + e.speed + " " + e.angle );
    say( enemy_path_length( &e ) );
end
```


El módulo se compila y se ejecuta como en [Un módulo mínimo](#un-módulo-mínimo), con estos nombres de archivo. El programa interpretado y el nativo escriben:

```
29 2 3 135
8
```


### Qué falla en PlayStation 3

| Código | En PlayStation 3 |
|---|---|
| `e->kind = 2` (enteros de un struct `packed`) | Correcto |
| `bgc_st_double( speed, bgc_ld_double( speed ) * 2.0 )` | Correcto |
| `*(double *) p` | Detiene el programa |
| `memcpy( &d, p, 8 )`, con `d` un `double` | Puede detener el programa: el compilador lo convierte en la lectura anterior |
| `e->speed *= 2.0`, con `e` un struct `packed` | Puede detener el programa: depende de las instrucciones que elija el compilador |
| `double * d = &e->speed;` y después `*d` | Detiene el programa. El compilador avisa con `-Waddress-of-packed-member` |

El mismo código funciona en PC, y también en el emulador RPCS3, que no lo detecta: el fallo solo aparece en una consola real.

Los argumentos de `params` están siempre alineados, así que `*(double *) &params[i]` es correcto.

### Arrays de `FLOAT`

`float * bgc_float_array( float * v, int64_t n, float ** copy )` da un array de `n` decimales a un código que lo lee directamente, como una biblioteca. Devuelve el mismo `v` o, en PlayStation 3 y solo si `v` no está alineado, una copia. Al final se llama siempre a `free( copy )`: `copy` vale `NULL` cuando no hubo copia. La función devuelve `NULL` si no hay memoria. Es solo para leer: lo que se escriba en la copia no llega al programa.

## Con una biblioteca externa

El ejemplo de `examples/24-user-module/` es un módulo que usa una biblioteca propia (`extlib/`). El manifiesto la añade con `@includedir extlib/include`, `@libdir extlib/lib` y `@lib mini`. Se compila desde esa carpeta:

```sh
ROOT=../..
BIN=$ROOT/build/linux-gnu/bin
export LD_LIBRARY_PATH=.:$BIN

mkdir -p extlib/lib                                          # la biblioteca externa
gcc -O2 -fPIC -Iextlib/include -c extlib/src/mini.c -o extlib/lib/mini.o
ar rcs extlib/lib/libmini.a extlib/lib/mini.o

gcc -O2 -fPIC -shared -DUSE_SDL2_GPU=1 -I$ROOT/bgdapps/include -I$ROOT/bgdapps/bgdrtm -I$ROOT/bgdcore/include \
    -I. -Iextlib/include libmod_vec2.c vec2.c -Lextlib/lib -lmini -L$BIN -lbgd3rtm -lm -o libmod3_vec2.so

$BIN/bgd3c vec2_demo.prg -o vec2_demo.dcb3 && $BIN/bgd3i vec2_demo.dcb3
$BIN/bgd3c -t c --project project vec2_demo.prg
cmake -S project -B project/build && cmake --build project/build && ./project/build/vec2_demo
```

## Inicializar otro módulo antes

Si la inicialización de un módulo necesita que otro ya esté inicializado, se lo pide al motor con `bgd_module_initialize` (en `bgdrtm.h`):

```c
void __bgdexport( libmod_hello, module_initialize )() {
    bgd_module_initialize( "libmod_gfx" );   /* primero el video */
    /* inicializacion propia */
}
```

En el manifiesto se escribe igual, dentro de `@init`:

```
@init
    bgd_module_initialize("libmod_gfx");
@end
```

El módulo pedido se inicializa una sola vez, así que el orden de los `import` del programa deja de importar. Hay que declararlo además en `modules_dependency`: sin eso, el programa nativo no lo incluye y la traducción da error. La función devuelve -1 si el módulo no existe. Las finalizaciones se ejecutan en el orden inverso al de las inicializaciones.

