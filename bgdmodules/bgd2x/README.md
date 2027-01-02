# Módulos traídos de BennuGD2

Este fork añade a BennuGD3 los módulos que usan los juegos hechos con BennuGD2 (por ejemplo KartsJuego) y que BennuGD3 todavía
no tiene. **No toca el core de BennuGD3** (`bgdcore`, `bgdapps`, ni los módulos oficiales): son módulos de terceros, como
`bgdmodules/libmod_example`, que se compilan como librerías aparte y no entran en `libbgdmod`.

| módulo | `import` | qué trae |
|---|---|---|
| `libmod_3d` | `"libmod_3d"` | el motor 3D (submódulo `engine/` = [Rufidj/libmod_3d](https://github.com/Rufidj/libmod_3d), rama `vulkan`) |
| `libmod_netx` | `"libmod_netx"` | `NET_UDP_*` (UDP con destino por mensaje), `NET_UDP_STUN`, `NET_GETLOCALADDR`, chat de voz `NET_VOICE_*` (Opus) |
| `libmod_video` | `"libmod_video"` | reproducción de vídeo y audio con FFmpeg (`VIDEO_*`), igual que en BennuGD2 |
| `libmod_extra` | `"libmod_extra"` | `TTF_LOAD` / `TTF_SET_SIZE` (FreeType), `SYSTEM_KEYBOARD_*`, capturas con `BGD_SHOT`, sonido generado con `PCM_*` |

En BennuGD2 `NET_UDP_*`, `TTF_*` y `SYSTEM_KEYBOARD_*` están dentro de `libmod_net`, `libmod_gfx` y `libmod_misc`. Aquí van en
módulos aparte para no cambiar los de BennuGD3, así que un juego de BennuGD2 que los use necesita además
`import "libmod_netx";` y/o `import "libmod_extra";`.

## Sonido generado (`PCM_*`, en `libmod_extra`)

Para sintetizadores, trackers o emuladores: el programa calcula las muestras y las va metiendo en una cola. Cada `PCM_OPEN`
abre un dispositivo de audio propio de SDL, así que no usa SDL_mixer y `MUSIC_PLAY` / `SOUND_PLAY` siguen sonando a la vez.
Muestras de 16 bits con signo (`short`), intercaladas izquierda/derecha si hay 2 canales.

| función | qué hace |
|---|---|
| `int PCM_OPEN(int frecuencia, int canales)` | abre la salida (1 o 2 canales); devuelve un id (1..8) o 0 |
| `int PCM_PUSH(int id, pointer datos, int bytes)` | añade muestras a la cola |
| `int PCM_QUEUED(int id)` | bytes que aún esperan: mantenerla entre 2 y 4 fotogramas evita cortes y retraso |
| `int PCM_CLEAR(int id)` | vacía la cola |
| `int PCM_PAUSE(int id, int pausa)` | 1 pausa, 0 sigue |
| `int PCM_CLOSE(int id)` | cierra la salida |

```bgd
import "libmod_extra";
short muestras[734];                           // 735 muestras = 1/60 s a 44100 Hz
int pcm = pcm_open(44100, 1);
loop
    // ... rellenar muestras ...
    if (pcm_queued(pcm) < 735 * 2 * 4) pcm_push(pcm, &muestras, 735 * 2); end
    frame;
end
```

## Compilar

```sh
git submodule update --init bgdmodules/libmod_3d/engine
./build.sh linux
```

Se compilan solos si están sus dependencias: OpenGL y SDL_gpu (3D; Vulkan va incluido con volk), FFmpeg (vídeo), FreeType (TTF), Opus (voz; sin Opus las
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
- `libmod_3d` usa `engine/bgd3/gen_native.py` (el build genera su `.bgdn` y lo deja en `<bin>/bgdn/`), que además resuelve las variables locales del módulo (`$loc()`).
- Los `.bgdn` están en el repo porque `bgdc` los recoge al configurar; el build los regenera si cambian las funciones.

## Límites conocidos

- **3D y Vulkan:** con OpenGL el motor dibuja dentro del contexto de SDL_gpu. Con Vulkan (lo que BennuGD3 usa por omisión)
  usa el mismo dispositivo que SDL_gpu: al cargarse pide Vulkan 1.3 con `GPU_SetVulkanDeviceRequest`, toma el dispositivo con
  `GPU_GetVulkanContext` y pinta en una imagen propia que se dibuja con `GPU_CreateImageUsingTexture` en el sitio del 3D dentro
  del orden del 2D. Si la GPU no llega a Vulkan 1.3 el 3D lo avisa y no dibuja: entonces `VIDEO_RENDERER=opengl`
  (o `G3D_BGD3_VULKAN=0`, que lo pide al cargarse). Con Vulkan aún no se usan gráficos de BennuGD como textura del 3D
  (`C3D_SPRITE`, `g3d_screen_create`). BennuGD3 cierra SDL_gpu antes que los módulos, así que al salir el 3D no libera la GPU.
- **TTF y UTF-8:** BennuGD3 dibuja el texto byte a byte con 256 glifos (`BGC_CHARSET_UTF8` está declarado pero no implementado en
  su core). `libmod_extra` aproxima las letras de 2 bytes `C3 xx` (tildes, ñ, ü): salen bien. Las de `C2 xx` (¡ ¿ º ª) no se
  pueden distinguir sin el core y salen con la letra de `C3` (por ejemplo, ¡ sale como á). `BGD_TTF_UTF8=0` usa Latin-1 puro.
- **Vídeo:** BennuGD3 crea la textura de un gráfico en el primer uso; `libmod_video` la crea al abrir el vídeo
  (`video_host.h`), porque escribe en ella directamente. Funciona con OpenGL y con Vulkan.
- `libmod_3d/engine/rhi/` (dentro del submódulo) es el mismo código que `modules/libbggpu` de BennuGD2 (solo la parte común; el
  backend GL está en el motor); `src/tools/sync_rhi.sh` los compara.
- **Compilaciones estáticas** (consolas, web): estos módulos no se compilan. `bgdapps/bgdi` enlaza como librería cada carpeta de
  `bgdmodules/`, así que dejan una librería vacía con su nombre (`bgd2x_empty_lib` en `bgd2x.cmake`) para que el intérprete
  enlace; un programa que los importe no compila en esa plataforma.
