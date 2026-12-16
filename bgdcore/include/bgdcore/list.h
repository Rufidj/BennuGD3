/*
 * libbgdcore - lista simple con pool de nodos reutilizables. Port de bgdapps/bgdrtm/list.c de BGD2.
 */
#ifndef BGDCORE_LIST_H
#define BGDCORE_LIST_H

#include <bgdcore/export.h>

BGC_BEGIN_DECLS

typedef void (*bgc_free_fn)(void *);

struct bgc_list_node;

typedef struct bgc_list {
    struct bgc_list_node *head;
    struct bgc_list_node *pool;
    int size;
    int pool_size;
    int max_pool_size;
} bgc_list;

/* max_pool_size: nodos que se conservan para reutilizar; -1 = 1024 por defecto. */
BGC_API bgc_list *bgc_list_create(int max_pool_size);
BGC_API void      bgc_list_free(bgc_list *list, bgc_free_fn free_fn);
BGC_API void      bgc_list_empty(bgc_list *list, bgc_free_fn free_fn);
BGC_API void      bgc_list_insertItem(bgc_list *list, void *data);
BGC_API void      bgc_list_removeItem(bgc_list *list, void *data, bgc_free_fn free_fn);
/* Recorrido: context debe empezar en NULL; devuelve NULL al terminar. */
BGC_API void     *bgc_list_walk(bgc_list *list, void **context);
BGC_API int       bgc_list_size(bgc_list *list);

BGC_END_DECLS

#endif
