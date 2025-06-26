#ifndef CPU_CACHE_H_
#define CPU_CACHE_H_

#include <utils/base.h>
#include <utils/comunicaciones.h>

#define CACHE_MISS ((unsigned)-1)

typedef struct {
    t_direccion pagina;
    unsigned indice_a_contenido;
    struct {
        bool bit_uso : 1;
        bool bit_modificado : 1;
    };
} EntradaCache;

typedef enum {
    // ??
    ALG_CACHE_INDEFINIDO = 0,
    ALG_CACHE_CLOCK,
    ALG_CACHE_CLOCK_M
} AlgoritmoDeReemplazoCache;

typedef struct {
    // Cuando es 0, se toma la caché como deshabilitada (TODO)
    unsigned n_entradas;
    unsigned puntero;
    unsigned n_entradas_en_uso;
    AlgoritmoDeReemplazoCache algoritmo;
    EntradaCache *entradas;
    // Puntero a buffer de tamaño n_entradas*tamanio_pagina
    void *paginas;
} CacheDePaginas;

void crear_cache(CacheDePaginas *cache, unsigned n_entradas, uint32_t tamanio_pagina);
void destruir_cache(CacheDePaginas *cache);

/*
 * Devuelve el índice dentro del array de entradas o CACHE_MISS
 */
unsigned buscar_entrada_en_cache(const CacheDePaginas *cache, t_direccion pagina);

void  *cache_hit(CacheDePaginas *cache, unsigned indice_entrada, uint32_t tamanio_pagina, bool modificado);

/*
 * El programador debe considerar cuándo escribir las páginas en el disco
 */
void *cache_miss(CacheDePaginas *cache, t_direccion nro_pagina, uint32_t tamanio_pagina, bool modificado);

/*
 * Retorna el marco de página buscado, el indice_entrada debe ser válido, y no
 * está definido qué pasa si no es válido.
 */
void *pagina_de_la_entrada(const CacheDePaginas *cache, unsigned indice_entrada, uint32_t tamanio_pagina);

#endif
