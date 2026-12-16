/*
 * libbgdcore - ficheros. Port de bgdapps/common/files.[ch] de BGD2.
 *
 *  - Por defecto un fichero se abre con gzopen: lee tanto ficheros planos como gzip, y ESCRIBE gzip. Para escribir
 *    o leer plano hay que poner un '0' en el modo ("rb0", "wb0").
 *  - Si un fichero "rb" no existe en disco, se busca entre los "xfiles" registrados (ficheros empaquetados dentro de
 *    un stub, es decir un .pkg/ejecutable con datos anexos) y despues en los directorios de bgc_file_addp().
 *  - Los enteros se leen/escriben siempre en little-endian (se intercambian bytes en hosts big-endian).
 *  - Las barras invertidas de los nombres se convierten a '/'.
 */
#ifndef BGDCORE_FILE_H
#define BGDCORE_FILE_H

#include <stdint.h>
#include <bgdcore/export.h>

BGC_BEGIN_DECLS

#ifdef _WIN32
#  define BGC_MAX_PATH      32768
#  define BGC_PATH_SEP      "\\"
#  define BGC_PATH_CHAR_SEP '\\'
#  define BGC_PATH_CHAR_ISEP '/'
#else
#  define BGC_MAX_PATH      4096
#  define BGC_PATH_SEP      "/"
#  define BGC_PATH_CHAR_SEP '/'
#  define BGC_PATH_CHAR_ISEP '\\'
#endif

typedef struct bgc_file bgc_file;

/* ---- apertura / cierre ---- */
BGC_API bgc_file *bgc_file_open(const char *filename, const char *mode);   /* NULL si falla */
BGC_API void      bgc_file_close(bgc_file *fp);                            /* acepta NULL */
BGC_API int       bgc_file_opened_count(void);                            /* ficheros abiertos ahora */

/* ---- lectura / escritura ---- */
BGC_API int  bgc_file_read(bgc_file *fp, void *buffer, int len);           /* bytes leidos */
BGC_API int  bgc_file_write(bgc_file *fp, const void *buffer, int len);    /* bytes escritos (0 en xfiles) */

/* Escalares: devuelven los bytes transferidos. */
BGC_API int bgc_file_readSint8 (bgc_file *fp, int8_t   *buffer);
BGC_API int bgc_file_readUint8 (bgc_file *fp, uint8_t  *buffer);
BGC_API int bgc_file_readSint16(bgc_file *fp, int16_t  *buffer);
BGC_API int bgc_file_readUint16(bgc_file *fp, uint16_t *buffer);
BGC_API int bgc_file_readSint32(bgc_file *fp, int32_t  *buffer);
BGC_API int bgc_file_readUint32(bgc_file *fp, uint32_t *buffer);
BGC_API int bgc_file_readSint64(bgc_file *fp, int64_t  *buffer);
BGC_API int bgc_file_readUint64(bgc_file *fp, uint64_t *buffer);

BGC_API int bgc_file_writeSint8 (bgc_file *fp, const int8_t   *buffer);
BGC_API int bgc_file_writeUint8 (bgc_file *fp, const uint8_t  *buffer);
BGC_API int bgc_file_writeSint16(bgc_file *fp, const int16_t  *buffer);
BGC_API int bgc_file_writeUint16(bgc_file *fp, const uint16_t *buffer);
BGC_API int bgc_file_writeSint32(bgc_file *fp, const int32_t  *buffer);
BGC_API int bgc_file_writeUint32(bgc_file *fp, const uint32_t *buffer);
BGC_API int bgc_file_writeSint64(bgc_file *fp, const int64_t  *buffer);
BGC_API int bgc_file_writeUint64(bgc_file *fp, const uint64_t *buffer);

/* Arrays de n elementos: devuelven los ELEMENTOS transferidos (los de 8 bits, los bytes). */
BGC_API int bgc_file_readSint8A  (bgc_file *fp, int8_t   *buffer, int n);
BGC_API int bgc_file_readUint8A  (bgc_file *fp, uint8_t  *buffer, int n);
BGC_API int bgc_file_readSint16A (bgc_file *fp, int16_t  *buffer, int n);
BGC_API int bgc_file_readUint16A (bgc_file *fp, uint16_t *buffer, int n);
BGC_API int bgc_file_readSint32A (bgc_file *fp, int32_t  *buffer, int n);
BGC_API int bgc_file_readUint32A (bgc_file *fp, uint32_t *buffer, int n);
BGC_API int bgc_file_readSint64A (bgc_file *fp, int64_t  *buffer, int n);
BGC_API int bgc_file_readUint64A (bgc_file *fp, uint64_t *buffer, int n);

BGC_API int bgc_file_writeSint8A (bgc_file *fp, const int8_t   *buffer, int n);
BGC_API int bgc_file_writeUint8A (bgc_file *fp, const uint8_t  *buffer, int n);
BGC_API int bgc_file_writeSint16A(bgc_file *fp, const int16_t  *buffer, int n);
BGC_API int bgc_file_writeUint16A(bgc_file *fp, const uint16_t *buffer, int n);
BGC_API int bgc_file_writeSint32A(bgc_file *fp, const int32_t  *buffer, int n);
BGC_API int bgc_file_writeUint32A(bgc_file *fp, const uint32_t *buffer, int n);
BGC_API int bgc_file_writeSint64A(bgc_file *fp, const int64_t  *buffer, int n);
BGC_API int bgc_file_writeUint64A(bgc_file *fp, const uint64_t *buffer, int n);

/* ---- texto ---- */
/* gets: lee una linea (incluye el '\n'); devuelve su longitud, 0 en EOF. */
BGC_API int bgc_file_gets (bgc_file *fp, char *buffer, int len);
BGC_API int bgc_file_puts (bgc_file *fp, const char *buffer);
/* qgets/qputs: una linea con escapes ("\\n" <-> salto de linea, "\\\\" <-> "\\"). qgets quita el '\n' final. */
BGC_API int bgc_file_qgets(bgc_file *fp, char *buffer, int len);
BGC_API int bgc_file_qputs(bgc_file *fp, const char *buffer);

/* ---- posicion ---- */
BGC_API long bgc_file_size  (bgc_file *fp);
BGC_API long bgc_file_pos   (bgc_file *fp);
BGC_API int  bgc_file_seek  (bgc_file *fp, long pos, int where);   /* SEEK_SET / SEEK_CUR / SEEK_END */
BGC_API void bgc_file_rewind(bgc_file *fp);
BGC_API int  bgc_file_flush (bgc_file *fp);
BGC_API int  bgc_file_eof   (bgc_file *fp);

/* ---- sistema de ficheros ---- */
BGC_API int  bgc_file_exists(const char *filename);
BGC_API int  bgc_file_remove(const char *filename);
BGC_API int  bgc_file_move  (const char *source_file, const char *target_file);

/* ---- rutas de busqueda y ficheros empaquetados ---- */
/* Anade un directorio donde buscar por nombre base los ficheros que no se encuentren (maximo 126). */
BGC_API void bgc_file_addp(const char *path);
/* Reserva espacio para `maxfiles` xfiles (llamar una vez). */
BGC_API void bgc_xfile_init(int maxfiles);
/* Registra el fichero `name` (offset/size dentro de `stubname`). `fp` debe ser un fichero normal abierto.
 * 0 si va bien, -1 si no cabe o el fichero no es valido. */
BGC_API int  bgc_file_add_xfile(bgc_file *fp, const char *stubname, long offset, const char *name, int size);

/* PS3: directorio contra el que se resuelven las rutas relativas. No hace nada en el resto de plataformas. */
BGC_API void bgc_file_set_working_directory(const char *dir);

/* ---- rutas ---- */
/* Ruta absoluta canonica (malloc: liberar con free) o NULL. */
BGC_API char *bgc_path_full(const char *rel_path);
/* Busca `filename` en los directorios de $PATH. Devuelve el DIRECTORIO donde esta (malloc) o NULL. */
BGC_API char *bgc_path_whereis(const char *filename);

BGC_END_DECLS

#endif
