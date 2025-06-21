#ifndef CPU_CACHE_H_
#define CPU_CACHE_H_

#include <utils/base.h>
#include <utils/comunicaciones.h>

#define ENTRADA_CACHE_NO_ENCONTRADA ((size_t)-1)

typedef struct {
    t_direccion pagina;
    unsigned indice_a_contenido;
    // ??
    bool activada;
} EntradaCache;

typedef enum {
    // ??
    ALG_CACHE_INDEFINIDO = 0,
    ALG_CACHE_CLOCK,
    ALG_CACHE_CLOCK_M
} AlgoritmoDeReemplazoCache;

typedef struct {
    AlgoritmoDeReemplazoCache algoritmo;
    unsigned n_entradas;
    EntradaCache *entradas;
    // Puntero a buffer de tamaño n_entradas*tamanio_pagina
    void *paginas;
} CacheDePaginas;

void crear_cache(CacheDePaginas *cache, size_t n_entradas, uint32_t tamanio_pagina);
void destruir_cache(CacheDePaginas *cache);

size_t buscar_entrada_en_cache(const CacheDePaginas *cache, t_direccion pagina);

/*
 * Retorna el marco de página buscado, el indice_entrada debe ser válido, y no
 * está definido qué pasa si no es válido.
 */
void *pagina_de_la_entrada(const CacheDePaginas *cache, size_t indice_entrada, uint32_t tamanio_pagina);

#endif
