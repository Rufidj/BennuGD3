# Módulos traídos de BennuGD2

Este fork añade a BennuGD3 los módulos que usan los juegos hechos con BennuGD2 (por ejemplo KartsJuego) y que BennuGD3 todavía
no tiene. **No toca el core de BennuGD3** (`bgdcore`, `bgdapps`, ni los módulos oficiales): son módulos de terceros, como
`bgdmodules/libmod_example`, que se compilan como librerías aparte y no entran en `libbgdmod`.

| módulo | `import` | qué trae |
|---|---|---|
| `libmod_3d` | `"libmod_3d"` | el motor 3D (submódulo `src/` = [Rufidj/libmod_3d](https://github.com/Rufidj/libmod_3d), rama `vulkan`) |
| `libmod_netx` | `"libmod_netx"` | `NET_UDP_*` (UDP con destino por mensaje), `NET_UDP_STUN`, `NET_GETLOCALADDR`, chat de voz `NET_VOICE_*` (Opus) |
| `libmod_video` | `"libmod_video"` | reproducción de vídeo y audio con FFmpeg (`VIDEO_*`), igual que en BennuGD2 |
| `libmod_extra` | `"libmod_extra"` | `TTF_LOAD` / `TTF_SET_SIZE` (FreeType), `SYSTEM_KEYBOARD_*`, capturas con `BGD_SHOT` |

En BennuGD2 `NET_UDP_*`, `TTF_*` y `SYSTEM_KEYBOARD_*` están dentro de `libmod_net`, `libmod_gfx` y `libmod_misc`. Aquí van en
módulos aparte para no cambiar los de BennuGD3, así que un juego de BennuGD2 que los use necesita además
`import "libmod_netx";` y/o `import "libmod_extra";`.

## Compilar

```sh
git submodule update --init bgdmodules/libmod_3d/src
./build.sh linux
```

Se compilan solos si están sus dependencias: OpenGL y SDL_gpu (3D), FFmpeg (vídeo), FreeType (TTF), Opus (voz; sin Opus las
funciones `NET_VOICE_*` existen pero no hacen nada). Dejan en `build/<plataforma>/bin/`:

- `libmod3_<x>.so`: el módulo para `bgd3i` (DCB);
- `lib<x>native.so` y `bgdn/libmod_<x>.bgdn`: lo mismo para `bgd3c -t c` (C nativo, sin intérprete).

## Cómo funciona el C nativo

Cada módulo es un solo `.c` de envoltorios `int64_t f( INSTANCE * my, int64_t * params )`, como en BennuGD2. Para el intérprete
se compila contra `bgdrtm`; para el C nativo, el **mismo** `.c` se compila con `BGDN_NATIVE` contra `libbgd3core` solo
(`bgdcore/native_compat.h`: `INSTANCE` es `bgc_instance` y las cadenas son punteros). El `.bgdn` del módulo traduce cada función
con `@wrap` a ese envoltorio, así que DCB y C nativo ejecutan exactamente el mismo código.

- `bgd2x/gen_native_wrap.py` genera el `.bgdn` (y los puntos de entrada `bgdn_w_*`) a partir de la tabla `FUNC` del módulo;
  `@init`/`@fini` si el módulo tiene `module_initialize`/`module_finalize`, y `@hook` por cada gancho de fotograma.
- `libmod_3d` usa `src/bgd3/gen_native.py`, que además resuelve las variables locales del módulo (`$loc()`).
- Los `.bgdn` están en el repo porque `bgdc` los recoge al configurar; el build los regenera si cambian las funciones.

## Límites conocidos

- **3D y Vulkan:** el motor dibuja con OpenGL dentro del contexto de SDL_gpu. BennuGD3 arranca con Vulkan por omisión y su
  SDL_gpu Vulkan no expone el dispositivo ni la pasada de dibujo, así que `libmod_3d` pide `VIDEO_RENDERER=opengl` al cargarse.
- **TTF y UTF-8:** BennuGD3 dibuja el texto byte a byte con 256 glifos (`BGC_CHARSET_UTF8` está declarado pero no implementado en
  su core). `libmod_extra` aproxima las letras de 2 bytes `C3 xx` (tildes, ñ, ü): salen bien. Las de `C2 xx` (¡ ¿ º ª) no se
  pueden distinguir sin el core y salen con la letra de `C3` (por ejemplo, ¡ sale como á). `BGD_TTF_UTF8=0` usa Latin-1 puro.
- **Vídeo:** BennuGD3 crea la textura de un gráfico en el primer uso; `libmod_video` la crea al abrir el vídeo
  (`video_host.h`), porque escribe en ella directamente. Funciona con OpenGL y con Vulkan.
- `libmod_3d/rhi/g_rhi.c` es una copia de `modules/libbggpu` de BennuGD2 (solo la parte común; el backend GL está en el motor).
