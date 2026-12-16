/*
 * c_project.h - directivas de construccion de los modulos (.bgdn) y generador de proyecto para `bgdc -t c --project`.
 * Diseno: docs/bgd3/PROYECTO_C.md y docs/bgd3/MODULOS_USUARIO.md.
 */
#ifndef BGDC_C_PROJECT_H
#define BGDC_C_PROJECT_H

/* Una directiva `@tipo[plataformas] valor` de un .bgdn de un modulo importado por el programa.
   `plats` es la lista ya expandida y separada por comas (NULL = todas); `neg` = la lista es una exclusion ([!windows]).
   Las rutas de `source`, `includedir`, `libdir`, `staticlib` y `frameworkdir` ya vienen absolutas. */
typedef struct {
    const char * module;
    const char * kind;
    const char * value;
    const char * plats;
    int          neg;
} c_dir;

/* Directivas de los modulos que importa el programa, en el orden en que se leyeron. Devuelve cuantas hay. */
int c_backend_directives( const c_dir ** list );

/* Escribe el proyecto en `dir`: CMakeLists.txt, Makefile, README y lo que pida la plataforma (linux, windows, macos, android, switch, ps3, all).
   `base` es el nombre del programa (el .c ya esta en `dir`/`base`.c). `bgdcore` = raiz de BGD3 o NULL (se deduce del bgdc); `data` = carpeta de ficheros del juego o NULL. 0 = error. */
int c_project_write( const char * dir, const char * base, const char * platform, const char * bgdcore, const char * data );

#endif
