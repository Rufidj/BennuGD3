# net

## Funciones

### `int bgc_net_init( void )`

> Cabecera: 0 / -1 (Winsock, Switch)

<!-- contrato:Funciones:bgc_net_init -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_net_exit( void )`

> Cabecera: 0 / -1 (Winsock, Switch)

<!-- contrato:Funciones:bgc_net_exit -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_net * bgc_net_open( int mode, int proto, const char * addr, int port )`

> Cabecera: addr NULL = cualquiera (servidor) o local (cliente). NULL si falla.

<!-- contrato:Funciones:bgc_net_open -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_net_close( bgc_net * n )`

<!-- contrato:Funciones:bgc_net_close -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_net_wait( bgc_list * socks, int timeout, bgc_list * events )`

> Cabecera: Espera actividad en los bgc_net de `socks` (timeout en ms, -1 = sin limite). Los que la tienen se anaden a `events` (que se vacia antes; puede ser NULL). Un servidor TCP anade el CLIENTE aceptado, que el llamador debe cerrar. Devuelve el numero de conexiones con eventos, 0 si vence el plazo, -1 si hay error.

<!-- contrato:Funciones:bgc_net_wait -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_net_send( bgc_net * n, const void * buf, size_t len )`

> Cabecera: Bytes enviados/recibidos, o -1. Enviar a un extremo que ya cerro devuelve -1 (BGD2 terminaba el programa con SIGPIPE).

<!-- contrato:Funciones:bgc_net_send -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_net_recv( bgc_net * n, void * buf, size_t len )`

<!-- contrato:Funciones:bgc_net_recv -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_net_available_bytes( bgc_net * n )`

<!-- contrato:Funciones:bgc_net_available_bytes -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_net_receive_buffer_size( bgc_net * n )`

<!-- contrato:Funciones:bgc_net_receive_buffer_size -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_net_remote_addr( bgc_net * n, char * buf, size_t size )`

> Cabecera: 0 / -1

<!-- contrato:Funciones:bgc_net_remote_addr -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_net_is_new_connection( const bgc_net * n )`

> Cabecera: 0 / -1

<!-- contrato:Funciones:bgc_net_is_new_connection -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_net_is_message_incoming( const bgc_net * n )`

<!-- contrato:Funciones:bgc_net_is_message_incoming -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->
