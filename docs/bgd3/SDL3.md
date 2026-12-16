# Problemas asociados a SDL3 (`sdl2-compat`)

Muchas distribuciones ya no traen SDL2: su `libSDL2` es `sdl2-compat`, la API de SDL2 sobre SDL3.

## Qué hace BGD3

En Linux se compila, enlaza y ejecuta con un **SDL2 real propio**, 2.28.4: `vendor/build-sdl2.sh` lo compila en `vendor/sdl2/` y lo usan `build.sh linux`, `vendor/build-sdl-gpu.sh linux` y la
compilación suelta de `bgdcore`. `build.sh` copia `libSDL2-2.0.so.0` junto a los binarios.

- `SDL_mixer` y `SDL_image` siguen siendo los del sistema (compilados contra `sdl2-compat`); en ejecución usan nuestro SDL2.
- Consolas, Windows, Android y macOS usan cada uno su SDL2; esto solo afecta a Linux.

## Limitaciones actuales

- **`screen_get()` con OpenGL o `SDL_Renderer`** puede devolver negro o un cuadro anterior: con `sdl2-compat`, y a ratos en
  X11 y en Windows bajo wine con `SDL_Renderer`. No se va a corregir; con Vulkan (el backend por defecto) funciona.
- **`SDL_PushEvent(SDL_TEXTINPUT)` se cae con `sdl2-compat`** (fallo de `sdl2-compat`). `bgdcore.input` y
  `bgdcore.diff_input` lo detectan y omiten el texto del teclado y la rueda sintética.
- **Valores por defecto:** `sdl2-compat` usa Wayland y PipeWire; el SDL2 propio, X11 y PulseAudio.

## Cómo no mezclar dos SDL

La mezcla es fácil y no da error al compilar:

- Un **enlace simbólico** a `SDL_mixer.h` del sistema hace que GCC lo resuelva hasta `/usr/include/SDL2` y coja de allí también
  `SDL_*.h`. Por eso `build-sdl2.sh` **copia** `SDL_mixer.h` y `SDL_image.h`.
- Compilar `SDL_gpu` o las pruebas sin indicar rutas usa las del sistema.

Comprobaciones:

```sh
# compilación: ningún fichero de dependencias debe nombrar /usr/include/SDL2
grep -rl "/usr/include/SDL2/" build/linux-gnu vendor/sdl-gpu/build/linux-gnu --include='*.o.d'
# enlace: solo debe aparecer vendor/sdl2
grep -rhoE "[^ ]*libSDL2\.so" $(find build/linux-gnu -name link.txt) | sort -u
# ejecución: ni /usr/lib/libSDL2 ni libSDL3
grep -oE "/[^ ]*libSDL[23][^ ]*" /proc/<pid>/maps | sort -u
```
