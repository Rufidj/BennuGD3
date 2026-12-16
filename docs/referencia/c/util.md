# util

## Funciones

### `void bgc_rand_seed(int64_t seed)`

> Cabecera: RAND_SEED (srand)

<!-- contrato:Funciones:bgc_rand_seed -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_rand_range(int64_t a, int64_t b)`

> Cabecera: RAND_SEED (srand) RAND: entero en [min,max] (usa rand() de C)

<!-- contrato:Funciones:bgc_rand_range -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_mem_set16(void *dst, uint16_t value, size_t count)`

> Cabecera: count en elementos, no en bytes

<!-- contrato:Funciones:bgc_mem_set16 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_mem_set32(void *dst, uint32_t value, size_t count)`

> Cabecera: count en elementos, no en bytes

<!-- contrato:Funciones:bgc_mem_set32 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_mem_set64(void *dst, uint64_t value, size_t count)`

<!-- contrato:Funciones:bgc_mem_set64 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_memory_free(void)`

> Cabecera: Memoria fisica en bytes. 0 si la plataforma no lo informa; -1 si falla la consulta.

<!-- contrato:Funciones:bgc_memory_free -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_memory_total(void)`

<!-- contrato:Funciones:bgc_memory_total -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->
