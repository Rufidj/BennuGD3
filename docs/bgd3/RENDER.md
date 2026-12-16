# Backend de render: Vulkan y OpenGL

## Reglas
- Donde la plataforma tiene Vulkan (Linux, Windows 64/32, Android) **Vulkan es lo primero**. PS4 es solo Vulkan.
  Switch, PS3 y macOS no tienen Vulkan y usan OpenGL.
- Los shaders son el mismo código GLSL 130 en los dos backends: con Vulkan se compilan a SPIR-V con glslang en
  tiempo de ejecución.

## Elección (se decide al crear la ventana; para cambiar hay que reiniciar)
| Cómo | Efecto |
|---|---|
| `set_mode(w, h)` | Automático: Vulkan y, si no arranca, OpenGL con un aviso en stderr |
| `set_mode(w, h, MODE_VULKAN)` | Fuerza Vulkan. Si no existe, falla: `set_mode` devuelve -1 |
| `set_mode(w, h, MODE_OPENGL)` | Fuerza OpenGL. Si no existe, falla |
| `VIDEO_RENDERER=auto\|vulkan\|opengl` | Igual que lo anterior y **manda sobre el programa** |

- Los flags solo cuentan en el **primer** `set_mode` (el que crea la ventana). Los siguientes no cambian el backend.
- `MODE_VULKAN` y `MODE_OPENGL` a la vez se ignoran y queda el modo automático.
- En PS4 siempre es Vulkan. Si el build no incluye Vulkan (`BGDCORE_VULKAN=OFF`: Switch, PS3, macOS), `MODE_VULKAN` falla.

## Saber cuál se usa
`get_renderer()` devuelve `"vulkan"`, `"opengl"` o `""` si todavía no hay ventana. En C: `bgc_gfx_get_renderer()`.

## Compilar
- `bgdcore`: opción CMake `BGDCORE_VULKAN` (ON por defecto salvo Switch, PS3 y macOS); define `BGC_VULKAN`.
- SDL_gpu: `cd vendor && ./build-sdl-gpu.sh <plataforma>` (Vulkan activado por defecto; OpenGL sigue incluido para el
  modo automático y para forzarlo). Windows y Android necesitan glslang: lo prepara `vendor/build-glslang.sh`
  (en `vendor/glslang/`, ignorado por git).
- PS4: `./build.sh ps4` compila el motor Vulkan (`PS4_RENDERER=software` para el antiguo).

## Pruebas
Xvfb no sirve para probar Vulkan (no presenta): usar pantalla real. Para simularlo roto: `VK_ICD_FILENAMES=/nonexistent`.
