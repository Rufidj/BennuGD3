# libbgd3core

Motor de bajo nivel de BennuGD 3: instancias con planificador (procesos con o sin gráfico, señales, jerarquía), gráficos,
entrada, audio, red, plataforma y utilidades (ficheros con gzip y paquetes, rutas, cadenas, regex, trigonometría por tabla,
geometría 2D, listas). Es una librería **C99**; se puede usar directamente desde C/C++ **sin DCB
ni intérprete**. La capa BGD (compilador, intérprete, módulos `libmod_*`) se construye encima.

Documentación de diseño: [`docs/bgd3/`](../docs/bgd3/) (`CAPAS.md`, `INSTANCES.md`, `EXEC_CONTRACT.md`).

Dependencias: un compilador C99 y **zlib**. Opcionales: **SDL2** (plataforma e input) y **SDL2_mixer** (audio); si no se encuentran, esas partes
se desactivan solas (`-DBGDCORE_WITH_SDL2=OFF` las desactiva a propósito).

## Compilar y probar

```bash
cmake -S bgdcore -B build-core -DBGDCORE_SANITIZE=ON      # sanitizers opcionales
cmake --build build-core
ctest --test-dir build-core --output-on-failure
./build-core/examples/01_virtual_processes     # más ejemplos en examples/
```

Opciones: `BGDCORE_WITH_SDL2`, `BGDCORE_FILE_SDL_RWOPS`, `BGDCORE_SHARED` (por defecto estática), `BGDCORE_BUILD_TESTS`, `BGDCORE_BUILD_EXAMPLES`, `BGDCORE_DIFF_TESTS`, `BGDCORE_SANITIZE`.
Dentro del árbol raíz: `-DBGD_BUILD_BGDCORE=ON` (respeta `LIBRARY_BUILD_TYPE` y `TARGET` de `build.sh`).

## Ejemplo mínimo

```c
#include <bgdcore/bgdcore.h>

static int tick(bgc_instance *o) {
    static int frames = 0;
    return ++frames < 60 ? 100 : BGC_END;  /* 100 = FRAME; BGC_END termina la instancia */
}

int main(void) {
    bgc_init(NULL);
    bgc_instance_desc d = {0};
    d.type = 1; d.exec = tick;
    bgc_instance_create(&d);
    bgc_run();                             /* hasta que no queden instancias o bgc_quit() */
    bgc_shutdown();
}
```

## Errores de carga

No es uniforme: cada función devuelve el valor que no puede ser un id válido (es lo que ve un DCB y lo fijan los tests contra BGD2).

| Función | Si falla |
|---|---|
| `bgc_gfx_load_fpg`, `bgc_gfx_font_load_file` | `-1` |
| `bgc_gfx_load_map`, `bgc_gfx_load_image`, `bgc_audio_load_sound`, `bgc_audio_load_music` | `0` |
| `bgc_gfx_media_load`, `bgc_file_open`, `bgc_dir_open`, `bgc_net_open` | `NULL` |
| `bgc_load_async` | `-1` (y `*result = -1`); `BGC_LOAD_WAITING` (-2) mientras carga |

## Estructura

```
include/bgdcore/   API pública (bgdcore.h es el punto de entrada)
src/               instance/ (planificador), base/, platform/, input/, audio/, gfx/
tests/             tests y datos de referencia generados con BGD2, incluidos los diferenciales contra su código
                   original (BGDCORE_DIFF_TESTS)
examples/          programas en C puro
bench/             benchmarks equivalentes a los de BGD2
```
