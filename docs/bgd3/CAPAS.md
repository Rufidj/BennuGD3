# Capas de BGD3

- **`libbgd3core` es la única librería de bajo nivel.** Tiene toda la lógica (gráficos, entrada, audio, red, ficheros, fuentes,
  colisión, dibujo, mapas...). Un programa en C la usa sin DCB, sin intérprete y sin tipos ni funciones de SDL.
- **Encima, solo enlace:** convierte `INSTANCE *` + `params[]` + cadenas del intérprete en llamadas al core, y lleva lo que solo
  tiene sentido con intérprete o compilador (`import`, tipos del DCB, depurador).

| Pregunta | Capa |
|---|---|
| ¿Un programa en C la querría llamar? | `libbgd3core` |
| ¿Toca `INSTANCE`, `params[]`, `string_get/new/discard`, `DCB_TYPEDEF`, `LOCQWORD(...)` o `import`? | enlace |
| ¿Usa SDL, SDL_gpu o SDL_mixer? | `libbgd3core` |

## Dónde está cada cosa
- `libbgd3mod`: los módulos gfx, input, misc, net, sound y debug en una sola librería (es solo empaquetado). `libmod3_ads` y
  `libmod3_iap` van aparte.
- Queda en la capa de enlace por decisión: `SORT`/`KSORT`/`QUICKSORT` (ordenan variables con tipos del DCB), el depurador, y la
  copia de estado de ratón y teclado entre las globales del DCB y el core.
- Los DCB de BGD2 listan `libbggfx`, `libbginput`, `libsdlhandler`... Una librería que no se encuentra se ignora con un aviso y
  falla al usarla. `regress/compat_dcb.prg` ejecuta en BGD3 un DCB compilado con BGD2.
- Cada layout compartido con el DCB (render, colisión, cabecera, globales de gfx) es una tabla X-macro en el core
  (`render_layout.h`, `state_layout.h`, `header_layout.h`) de la que salen la struct de C y el texto DCB.
- `REGEX` usa el motor propio del core en todas las plataformas (ver «Regex»).

## Diferencias respecto a BGD2
- `NET_OPEN` a un servidor que no responde no imprime mensajes; el programa recibe `NULL`.
- Paletas con gráfico nulo o rango no válido: devuelven -1 en lugar de caerse.

## Política de ABI de módulos
Cada librería que carga el intérprete exporta `bgd_abi` (`bgdapps/include/bgddl.h`); una sin `bgd_abi` (las de BGD2) se rechaza.

| Política | La declara con | Carga si | Para quién |
|---|---|---|---|
| `BGD_ABI_EXACT` | `BGD_ABI_EXPORT_EXACT` | `BGD_INTERNAL_ABI` es **igual** | módulos oficiales: usan estructuras internas y se recompilan con cada versión |
| `BGD_ABI_COMPATIBLE` | `BGD_ABI_EXPORT_COMPATIBLE` | `BGD_API_MAJOR` igual y `BGD_API_MINOR` del intérprete mayor o igual | módulos de terceros que usan solo la interfaz pública |

Interfaz pública: fixups por nombre, `LOCINT64`/`GLOINT64` y afines, `DLSYSFUNCS`, `HOOK` y
`constants_def`/`types_def`/`globals_def`/`locals_def`. No incluye las estructuras del core.

- `BGD_INTERNAL_ABI`: subir si cambia el layout de `INSTANCE`, `bgc_header`, `bgc_render`, `bgc_collider`, `DLVARFIXUP`, `HOOK` o
  la firma de una función de `libbgd3rtm`/`libbgd3core` que usen los módulos oficiales.
- `BGD_API_MAJOR` (y `MINOR` a 0): se rompe algo de la interfaz pública. `BGD_API_MINOR`: se añade sin romper.

Plantilla para terceros: `bgdmodules/libmod_example`; tutorial: `examples/24-user-module`. Prueba: `ctest -R abi`.

## Decisiones de diseño
- Desde C, `libbgd3core` da la misma funcionalidad que `bgd3i` + módulos, con funciones C normales (prefijo `bgc_`).
- El formato DCB se conserva: un `.dcb` de BGD2 corre sin recompilar. El depurador es solo del intérprete.
- Cada cambio compila y deja un producto usable (`scripts/bgd3/check_product.sh`).

## Regex
Se usa en todas las plataformas el motor propio, igualado al de glibc (`ctest -R regex_glibc`).
- En `REGEX()`, `+` y `?` son literales (el operador es `\\+`) y no hay ICASE real, igual que en BGD2.
- Diferencias conocidas con glibc que no se van a resolver: repeticiones apiladas (`a*{1,2}`, `x+{2}`), alternativa vacía
  inicial (`|a`) y registros de grupo en `(a*)*` y `(a*)+`.

## Pruebas de memoria
LeakSanitizer informa unos 200 B en los tests con SDL: son de bibliotecas del sistema (ALSA/PulseAudio), no de `bgdcore`.
