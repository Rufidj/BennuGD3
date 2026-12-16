# input

## Funciones

### `int bgc_hotkey_add(int64_t mod, int64_t scancode, bgc_hotkey_fn callback)`

> Cabecera: Registra un hotkey: se llama cuando se pulsa la tecla con todos los modificadores de `mod` (SDL_Keymod). OJO (comportamiento de BGD2): el parametro `scancode` se compara con el SDL_Keycode de la tecla (SDLK_*), no con el SDL_Scancode; 0 = cualquier tecla. Si el callback devuelve distinto de 0, la tecla no llega al programa.

<!-- contrato:Funciones:bgc_hotkey_add -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_key_pressed(int bgd_keycode)`

> Cabecera: Codigos de tecla de BGD (1..127, estilo DOS: _ESC = 1). 1 si esta pulsada.

<!-- contrato:Funciones:bgc_key_pressed -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_key_down(int bgd_keycode)`

> Cabecera: 1 solo en el frame en que se pulso / solto.

<!-- contrato:Funciones:bgc_key_down -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_key_up(int bgd_keycode)`

<!-- contrato:Funciones:bgc_key_up -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `const bgc_input_state *bgc_input_get_state(void)`

<!-- contrato:Funciones:bgc_input_get_state -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_input_set_view(int width, int height, double off_x, double off_y, double scale_w, double scale_h)`

> Cabecera: Transformacion de las coordenadas de raton/tactil, normalmente la que fija el render (ventana escalada): x_vista = (x_ventana - off_x) / scale_w (tactil: x_norm * width - off_x) Por defecto: identidad (off 0, scale 1).

<!-- contrato:Funciones:bgc_input_set_view -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_input_init(void)`

> Cabecera: Los hace bgc_init() con BGC_INIT_INPUT. Registran los hooks de frame.

<!-- contrato:Funciones:bgc_input_init -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_input_shutdown(void)`

<!-- contrato:Funciones:bgc_input_shutdown -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_input_is_initialized(void)`

<!-- contrato:Funciones:bgc_input_is_initialized -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_input_update(void)`

> Cabecera: Bombea eventos y actualiza todo el input (para programas que no usan el dispatcher).

<!-- contrato:Funciones:bgc_input_update -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_input_keyboard_init(void)`

> Cabecera: Por pasos, para quien procese cada parte en su propio orden (la capa BGD, con bgc_set_auto_hooks(0)). Cada parte se puede usar sin bgc_input_init. 0 / -1

<!-- contrato:Funciones:bgc_input_keyboard_init -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_input_keyboard_exit(void)`

> Cabecera: 0 / -1

<!-- contrato:Funciones:bgc_input_keyboard_exit -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_input_keyboard_process(void)`

> Cabecera: una vez por frame, despues de bgc_platform_pump

<!-- contrato:Funciones:bgc_input_keyboard_process -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_input_joy_init(void)`

> Cabecera: una vez por frame, despues de bgc_platform_pump 0 / -1

<!-- contrato:Funciones:bgc_input_joy_init -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_input_joy_exit(void)`

> Cabecera: 0 / -1

<!-- contrato:Funciones:bgc_input_joy_exit -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_input_joy_process(void)`

> Cabecera: altas y bajas de mandos

<!-- contrato:Funciones:bgc_input_joy_process -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_input_touch_init(void)`

> Cabecera: altas y bajas de mandos segun bgc_touch_set_mode

<!-- contrato:Funciones:bgc_input_touch_init -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_input_touch_process(void)`

> Cabecera: segun bgc_touch_set_mode usa la vista de bgc_input_set_view, con su ancho y alto

<!-- contrato:Funciones:bgc_input_touch_process -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_input_sensors_init(void)`

> Cabecera: usa la vista de bgc_input_set_view, con su ancho y alto

<!-- contrato:Funciones:bgc_input_sensors_init -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_input_sensors_exit(void)`

<!-- contrato:Funciones:bgc_input_sensors_exit -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_input_sensors_process(void)`

<!-- contrato:Funciones:bgc_input_sensors_process -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_input_mouse_init(void)`

<!-- contrato:Funciones:bgc_input_mouse_init -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_input_mouse_process(void)`

> Cabecera: usa la vista de bgc_input_set_view

<!-- contrato:Funciones:bgc_input_mouse_process -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_input_mouse_set_relative(int on)`

> Cabecera: Modo relativo: puntero oculto y atrapado en la ventana; el movimiento se lee con get_motion aunque se llegue al borde. Devuelve 0, o -1 si la plataforma no lo admite.

<!-- contrato:Funciones:bgc_input_mouse_set_relative -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_input_mouse_get_motion(int64_t *dx, int64_t *dy)`

<!-- contrato:Funciones:bgc_input_mouse_get_motion -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_input_state *bgc_input_mutable_state(void)`

> Cabecera: El mismo estado de bgc_input_get_state, modificable (p.ej. para reflejar lo que el programa escribe en keyboard.*).

<!-- contrato:Funciones:bgc_input_mutable_state -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_touch_set_mode(int mode)`

> Cabecera: Hay que llamarla antes de bgc_input_init para que tenga efecto.

<!-- contrato:Funciones:bgc_touch_set_mode -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_touch_point *bgc_input_touches(void)`

> Cabecera: BGC_MAX_TOUCHES elementos

<!-- contrato:Funciones:bgc_input_touches -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_input_bind_touches(bgc_touch_point *external)`

> Cabecera: Redirige el array de toques a memoria del llamador (p.ej. la variable global `touches` de un DCB). NULL = el interno.

<!-- contrato:Funciones:bgc_input_bind_touches -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_sensor_data *bgc_input_sensors(void)`

> Cabecera: BGC_MAX_SENSORS elementos

<!-- contrato:Funciones:bgc_input_sensors -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_input_bind_sensors(bgc_sensor_data *external)`

> Cabecera: BGC_MAX_SENSORS elementos antes de bgc_input_init

<!-- contrato:Funciones:bgc_input_bind_sensors -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_joy_type_specific(int64_t joy)`

> Cabecera: tipo (SDL_JoystickType) y capacidades (SDL_bool) del mando; int para no exigir cabeceras de SDL

<!-- contrato:Funciones:bgc_joy_type_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_joy_type(void)`

<!-- contrato:Funciones:bgc_joy_type -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_joy_has_led_specific(int64_t joy)`

<!-- contrato:Funciones:bgc_joy_has_led_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_joy_has_led(void)`

<!-- contrato:Funciones:bgc_joy_has_led -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_joy_has_rumble_specific(int64_t joy)`

<!-- contrato:Funciones:bgc_joy_has_rumble_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_joy_has_rumble(void)`

<!-- contrato:Funciones:bgc_joy_has_rumble -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_joy_has_rumble_triggers_specific(int64_t joy)`

<!-- contrato:Funciones:bgc_joy_has_rumble_triggers_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_joy_has_rumble_triggers(void)`

<!-- contrato:Funciones:bgc_joy_has_rumble_triggers -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_num(void)`

> Cabecera: mandos presentes en el sistema (SDL_NumJoysticks)

<!-- contrato:Funciones:bgc_joy_num -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_select(int64_t joy)`

> Cabecera: mandos presentes en el sistema (SDL_NumJoysticks) mando "actual" para las funciones sin _specific; devuelve el anterior

<!-- contrato:Funciones:bgc_joy_select -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_is_attached_specific(int64_t joy)`

> Cabecera: mando "actual" para las funciones sin _specific; devuelve el anterior

<!-- contrato:Funciones:bgc_joy_is_attached_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_joy_name_specific(int64_t joy)`

<!-- contrato:Funciones:bgc_joy_name_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_buttons_specific(int64_t joy)`

<!-- contrato:Funciones:bgc_joy_buttons_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_axes_specific(int64_t joy)`

<!-- contrato:Funciones:bgc_joy_axes_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_hats_specific(int64_t joy)`

<!-- contrato:Funciones:bgc_joy_hats_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_balls_specific(int64_t joy)`

<!-- contrato:Funciones:bgc_joy_balls_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_get_button_specific(int64_t joy, int64_t button)`

<!-- contrato:Funciones:bgc_joy_get_button_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_get_position_specific(int64_t joy, int64_t axis)`

<!-- contrato:Funciones:bgc_joy_get_position_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_get_hat_specific(int64_t joy, int64_t hat)`

<!-- contrato:Funciones:bgc_joy_get_hat_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_get_ball_specific(int64_t joy, int64_t ball, int64_t *dx, int64_t *dy)`

<!-- contrato:Funciones:bgc_joy_get_ball_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_get_accel_specific(int64_t joy, float *x, float *y, float *z)`

> Cabecera: sensores del mando: aceleracion en m/s^2 (con la gravedad) y giro en rad/s, ejes de SDL; 0, o -1 si no tiene el sensor

<!-- contrato:Funciones:bgc_joy_get_accel_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_get_gyro_specific(int64_t joy, float *x, float *y, float *z)`

<!-- contrato:Funciones:bgc_joy_get_gyro_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_powerlevel_specific(int64_t joy)`

<!-- contrato:Funciones:bgc_joy_powerlevel_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_query_specific(int64_t joy, int64_t element, int64_t arg1)`

<!-- contrato:Funciones:bgc_joy_query_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_set_specific(int64_t joy, int64_t element, int64_t arg1, int64_t arg2, int64_t arg3)`

<!-- contrato:Funciones:bgc_joy_set_specific -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_joy_name(void)`

> Cabecera: Variantes sobre el mando seleccionado con bgc_joy_select.

<!-- contrato:Funciones:bgc_joy_name -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_buttons(void)`

<!-- contrato:Funciones:bgc_joy_buttons -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_axes(void)`

<!-- contrato:Funciones:bgc_joy_axes -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_hats(void)`

<!-- contrato:Funciones:bgc_joy_hats -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_balls(void)`

<!-- contrato:Funciones:bgc_joy_balls -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_get_button(int64_t button)`

<!-- contrato:Funciones:bgc_joy_get_button -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_get_position(int64_t axis)`

<!-- contrato:Funciones:bgc_joy_get_position -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_get_hat(int64_t hat)`

<!-- contrato:Funciones:bgc_joy_get_hat -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_get_ball(int64_t ball, int64_t *dx, int64_t *dy)`

<!-- contrato:Funciones:bgc_joy_get_ball -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_get_accel(float *x, float *y, float *z)`

<!-- contrato:Funciones:bgc_joy_get_accel -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_get_gyro(float *x, float *y, float *z)`

<!-- contrato:Funciones:bgc_joy_get_gyro -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_powerlevel(void)`

<!-- contrato:Funciones:bgc_joy_powerlevel -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_joy_is_attached(void)`

<!-- contrato:Funciones:bgc_joy_is_attached -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->
