# Instancias en libbgd3core (contrato)

Cabecera: `bgdcore/include/bgdcore/instance.h` (detalle) y `bgdcore/process.h` (macros). Ejemplo: `bgdcore/examples/02_frame_on_exit.c`.
Test: `bgdcore/tests/test_process.c`.

| Callback | Firma | Cuándo |
|---|---|---|
| `exec` (obligatorio) | `int (bgc_instance *)` | lógica; devuelve consumo del frame o `BGC_END` |
| `on_exit` | `int (bgc_instance *)` | al terminar o al matarla (`ONEXIT`); puede durar frames |
| `on_create`, `on_pre_exec`, `on_destroy` | `void (bgc_instance *)` | como antes |

- Consumo: 100 = `FRAME`, 50 = `FRAME(50)`, 0 = repetir en el mismo frame (devolver siempre 0 cuelga el frame).
- `BGC_END` en `exec` pasa a `on_exit` en la misma pasada; en `on_exit` destruye. Sin `on_exit`, destruye.
- Matada mientras se ejecuta: al retornar entra en `on_exit` en esa pasada y se ignora el consumo devuelto.
- En `on_exit` la instancia está DEAD: no cuenta como viva, no le afectan señales ni `let_me_alone`.
- `bgc_instance_destroy` y `bgc_shutdown`: solo `on_destroy`.
- `BGC_INSTANCE_MANUAL_EXIT`: la capa superior gestiona la muerte (lo usa `bgd3i`; `exec` devuelve 0 porque ajusta `frame_percent` él mismo).
- `BEGIN(me)` / `FRAME(x)` / `END`: `goto` a etiqueta (GCC/clang, sin MSVC). Las locales de C no sobreviven a un `FRAME`.
- Duplicar (`BGC_INSTANCE_INHERIT`) no copia `resume` ni la memoria de usuario: quien clone en C debe copiar ambas.
