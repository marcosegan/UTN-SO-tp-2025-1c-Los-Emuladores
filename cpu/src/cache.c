#include "cache.h"

void crear_cache(CacheDePaginas *cache, size_t n_entradas, uint32_t tamanio_pagina) {

    cache->n_entradas = n_entradas;

    /*
     * Buffer que contiene primero a las entradas y después a las páginas (todo en uno)
     */
    uint8_t *buffer =
        malloc_o_abort(
            n_entradas * (sizeof(EntradaCache)+tamanio_pagina)
        );

    // Reservo la primera región para las entradas
    cache->entradas = (EntradaCache*)buffer;
    buffer += n_entradas*sizeof(EntradaCache);

    // Reservo la segunda región para las páginas
    cache->paginas = (void*)buffer;

    // Desactivo todas las entradas
    memset(cache->entradas, 0x00, n_entradas*sizeof(EntradaCache));
}

void destruir_cache(CacheDePaginas *cache) {

    // Coincide con el valor devuelto por malloc
    void *const buffer = cache->entradas;

    free(buffer);

    cache->entradas = NULL;
    cache->paginas = NULL;
}

size_t buscar_entrada_en_cache(const CacheDePaginas *cache, t_direccion pagina) {

    // Búsqueda secuencial por las entradas
    for (size_t i = 0; i < cache->n_entradas; i++) {
        if (cache->entradas[i].activada && cache->entradas[i].pagina == pagina) {
            return i;
        }
    }
    return ENTRADA_CACHE_NO_ENCONTRADA;
}

void *pagina_de_la_entrada(const CacheDePaginas *cache, size_t indice_entrada, uint32_t tamanio_pagina) {
    size_t posicion_en_bytes =
        tamanio_pagina*cache->entradas[indice_entrada].indice_a_contenido;

    return ((uint8_t*)cache->paginas)+posicion_en_bytes;
}
