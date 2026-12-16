# file

## Funciones

### `bgc_file *bgc_file_open(const char *filename, const char *mode)`

> Cabecera: ---- apertura / cierre ---- NULL si falla

<!-- contrato:Funciones:bgc_file_open -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_file_close(bgc_file *fp)`

> Cabecera: NULL si falla acepta NULL

<!-- contrato:Funciones:bgc_file_close -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_opened_count(void)`

> Cabecera: acepta NULL ficheros abiertos ahora

<!-- contrato:Funciones:bgc_file_opened_count -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_read(bgc_file *fp, void *buffer, int len)`

> Cabecera: ---- lectura / escritura ---- bytes leidos

<!-- contrato:Funciones:bgc_file_read -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_write(bgc_file *fp, const void *buffer, int len)`

> Cabecera: bytes leidos bytes escritos (0 en xfiles)

<!-- contrato:Funciones:bgc_file_write -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_readSint8 (bgc_file *fp, int8_t *buffer)`

> Cabecera: Escalares: devuelven los bytes transferidos.

<!-- contrato:Funciones:bgc_file_readSint8 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_readUint8 (bgc_file *fp, uint8_t *buffer)`

<!-- contrato:Funciones:bgc_file_readUint8 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_readSint16(bgc_file *fp, int16_t *buffer)`

<!-- contrato:Funciones:bgc_file_readSint16 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_readUint16(bgc_file *fp, uint16_t *buffer)`

<!-- contrato:Funciones:bgc_file_readUint16 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_readSint32(bgc_file *fp, int32_t *buffer)`

<!-- contrato:Funciones:bgc_file_readSint32 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_readUint32(bgc_file *fp, uint32_t *buffer)`

<!-- contrato:Funciones:bgc_file_readUint32 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_readSint64(bgc_file *fp, int64_t *buffer)`

<!-- contrato:Funciones:bgc_file_readSint64 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_readUint64(bgc_file *fp, uint64_t *buffer)`

<!-- contrato:Funciones:bgc_file_readUint64 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_writeSint8 (bgc_file *fp, const int8_t *buffer)`

<!-- contrato:Funciones:bgc_file_writeSint8 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_writeUint8 (bgc_file *fp, const uint8_t *buffer)`

<!-- contrato:Funciones:bgc_file_writeUint8 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_writeSint16(bgc_file *fp, const int16_t *buffer)`

<!-- contrato:Funciones:bgc_file_writeSint16 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_writeUint16(bgc_file *fp, const uint16_t *buffer)`

<!-- contrato:Funciones:bgc_file_writeUint16 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_writeSint32(bgc_file *fp, const int32_t *buffer)`

<!-- contrato:Funciones:bgc_file_writeSint32 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_writeUint32(bgc_file *fp, const uint32_t *buffer)`

<!-- contrato:Funciones:bgc_file_writeUint32 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_writeSint64(bgc_file *fp, const int64_t *buffer)`

<!-- contrato:Funciones:bgc_file_writeSint64 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_writeUint64(bgc_file *fp, const uint64_t *buffer)`

<!-- contrato:Funciones:bgc_file_writeUint64 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_readSint8A (bgc_file *fp, int8_t *buffer, int n)`

> Cabecera: Arrays de n elementos: devuelven los ELEMENTOS transferidos (los de 8 bits, los bytes).

<!-- contrato:Funciones:bgc_file_readSint8A -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_readUint8A (bgc_file *fp, uint8_t *buffer, int n)`

<!-- contrato:Funciones:bgc_file_readUint8A -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_readSint16A (bgc_file *fp, int16_t *buffer, int n)`

<!-- contrato:Funciones:bgc_file_readSint16A -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_readUint16A (bgc_file *fp, uint16_t *buffer, int n)`

<!-- contrato:Funciones:bgc_file_readUint16A -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_readSint32A (bgc_file *fp, int32_t *buffer, int n)`

<!-- contrato:Funciones:bgc_file_readSint32A -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_readUint32A (bgc_file *fp, uint32_t *buffer, int n)`

<!-- contrato:Funciones:bgc_file_readUint32A -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_readSint64A (bgc_file *fp, int64_t *buffer, int n)`

<!-- contrato:Funciones:bgc_file_readSint64A -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_readUint64A (bgc_file *fp, uint64_t *buffer, int n)`

<!-- contrato:Funciones:bgc_file_readUint64A -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_writeSint8A (bgc_file *fp, const int8_t *buffer, int n)`

<!-- contrato:Funciones:bgc_file_writeSint8A -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_writeUint8A (bgc_file *fp, const uint8_t *buffer, int n)`

<!-- contrato:Funciones:bgc_file_writeUint8A -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_writeSint16A(bgc_file *fp, const int16_t *buffer, int n)`

<!-- contrato:Funciones:bgc_file_writeSint16A -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_writeUint16A(bgc_file *fp, const uint16_t *buffer, int n)`

<!-- contrato:Funciones:bgc_file_writeUint16A -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_writeSint32A(bgc_file *fp, const int32_t *buffer, int n)`

<!-- contrato:Funciones:bgc_file_writeSint32A -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_writeUint32A(bgc_file *fp, const uint32_t *buffer, int n)`

<!-- contrato:Funciones:bgc_file_writeUint32A -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_writeSint64A(bgc_file *fp, const int64_t *buffer, int n)`

<!-- contrato:Funciones:bgc_file_writeSint64A -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_writeUint64A(bgc_file *fp, const uint64_t *buffer, int n)`

<!-- contrato:Funciones:bgc_file_writeUint64A -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_gets (bgc_file *fp, char *buffer, int len)`

> Cabecera: gets: lee una linea (incluye el '\n'); devuelve su longitud, 0 en EOF.

<!-- contrato:Funciones:bgc_file_gets -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_puts (bgc_file *fp, const char *buffer)`

<!-- contrato:Funciones:bgc_file_puts -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_qgets(bgc_file *fp, char *buffer, int len)`

> Cabecera: qgets/qputs: una linea con escapes ("\\n" <-> salto de linea, "\\\\" <-> "\\"). qgets quita el '\n' final.

<!-- contrato:Funciones:bgc_file_qgets -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_qputs(bgc_file *fp, const char *buffer)`

<!-- contrato:Funciones:bgc_file_qputs -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `long bgc_file_size (bgc_file *fp)`

> Cabecera: ---- posicion ----

<!-- contrato:Funciones:bgc_file_size -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `long bgc_file_pos (bgc_file *fp)`

<!-- contrato:Funciones:bgc_file_pos -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_seek (bgc_file *fp, long pos, int where)`

> Cabecera: SEEK_SET / SEEK_CUR / SEEK_END

<!-- contrato:Funciones:bgc_file_seek -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_file_rewind(bgc_file *fp)`

> Cabecera: SEEK_SET / SEEK_CUR / SEEK_END

<!-- contrato:Funciones:bgc_file_rewind -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_flush (bgc_file *fp)`

<!-- contrato:Funciones:bgc_file_flush -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_eof (bgc_file *fp)`

<!-- contrato:Funciones:bgc_file_eof -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_exists(const char *filename)`

> Cabecera: ---- sistema de ficheros ----

<!-- contrato:Funciones:bgc_file_exists -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_remove(const char *filename)`

<!-- contrato:Funciones:bgc_file_remove -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_move (const char *source_file, const char *target_file)`

<!-- contrato:Funciones:bgc_file_move -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_file_addp(const char *path)`

> Cabecera: Anade un directorio donde buscar por nombre base los ficheros que no se encuentren (maximo 126).

<!-- contrato:Funciones:bgc_file_addp -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_xfile_init(int maxfiles)`

> Cabecera: Reserva espacio para `maxfiles` xfiles (llamar una vez).

<!-- contrato:Funciones:bgc_xfile_init -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_file_add_xfile(bgc_file *fp, const char *stubname, long offset, const char *name, int size)`

> Cabecera: Registra el fichero `name` (offset/size dentro de `stubname`). `fp` debe ser un fichero normal abierto. 0 si va bien, -1 si no cabe o el fichero no es valido.

<!-- contrato:Funciones:bgc_file_add_xfile -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_file_set_working_directory(const char *dir)`

> Cabecera: PS3: directorio contra el que se resuelven las rutas relativas. No hace nada en el resto de plataformas.

<!-- contrato:Funciones:bgc_file_set_working_directory -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_path_full(const char *rel_path)`

> Cabecera: Ruta absoluta canonica (malloc: liberar con free) o NULL.

<!-- contrato:Funciones:bgc_path_full -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_path_whereis(const char *filename)`

> Cabecera: Busca `filename` en los directorios de $PATH. Devuelve el DIRECTORIO donde esta (malloc) o NULL.

<!-- contrato:Funciones:bgc_path_whereis -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->
