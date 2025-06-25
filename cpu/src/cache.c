#include "cache.h"

void crear_cache(CacheDePaginas *cache, unsigned n_entradas, uint32_t tamanio_pagina) {

    cache->n_entradas = n_entradas;
    cache->n_entradas_en_uso = 0;
    cache->puntero = 0;
    cache->algoritmo = ALG_CACHE_INDEFINIDO;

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

void *cache_hit(CacheDePaginas *cache, unsigned indice_entrada, uint32_t tamanio_pagina, bool modificado) {

    if (cache->algoritmo == ALG_CACHE_CLOCK) {

    }
    else if (cache->algoritmo == ALG_CACHE_CLOCK_M) {

    }

    return pagina_de_la_entrada(cache, indice_entrada, tamanio_pagina);
}

static inline void avanzar_puntero(CacheDePaginas *cache) {
    cache->puntero = (cache->puntero+1) % (cache->n_entradas);
}

static void cache_miss_clock_m(CacheDePaginas *cache) {
    const unsigned puntero_inicial = cache->puntero;

    // Soy re atrevido, uso goto :O
paso_1:
    while
        (  cache->entradas[cache->puntero].bit_uso
        || cache->entradas[cache->puntero].bit_modificado
    ){
        avanzar_puntero(cache);
        if (cache->puntero == puntero_inicial)
            goto paso_2;
    }
    return;

paso_2:
    while
        (  cache->entradas[cache->puntero].bit_uso
        || !cache->entradas[cache->puntero].bit_modificado
    ){

        cache->entradas[cache->puntero].bit_uso = false;
        avanzar_puntero(cache);
        if (cache->puntero == puntero_inicial)
            goto paso_1;
    }
}

static void cache_miss_clock(CacheDePaginas *cache) {
    while (cache->entradas[cache->puntero].bit_uso) {
        cache->entradas[cache->puntero].bit_uso = false;
        avanzar_puntero(cache);
    }
}

void*cache_miss(CacheDePaginas *cache,
                t_direccion nro_pagina,
                uint32_t tamanio_pagina,
                bool modificado
){
    unsigned indice_libre;

    if (cache->n_entradas_en_uso != cache->n_entradas) {
        indice_libre = cache->n_entradas_en_uso;
        cache->n_entradas_en_uso++;
        avanzar_puntero(cache);
    }
    else {
        if (cache->algoritmo == ALG_CACHE_CLOCK)
            cache_miss_clock(cache);
        else
            cache_miss_clock_m(cache);

        // Reemplazo y avanzo una vez más
        indice_libre = cache->puntero;
        avanzar_puntero(cache);
    }

    // Ambos algoritmos

    // xD
    cache->entradas[indice_libre].pagina = nro_pagina;
    cache->entradas[indice_libre].indice_a_contenido = indice_libre;
    cache->entradas[indice_libre].bit_uso = true;
    cache->entradas[indice_libre].bit_modificado = modificado;

    assert(cache->entradas[indice_libre].bit_modificado == modificado);

    return pagina_de_la_entrada(cache, indice_libre, tamanio_pagina);
}


unsigned buscar_entrada_en_cache(const CacheDePaginas *cache, t_direccion pagina) {

    // Búsqueda secuencial por las entradas
    for (unsigned i = 0; i < cache->n_entradas_en_uso; i++) {
        if (cache->entradas[i].pagina == pagina) {
            return i;
        }
    }
    return CACHE_MISS;
}

void *pagina_de_la_entrada(const CacheDePaginas *cache, unsigned indice_entrada, uint32_t tamanio_pagina) {
    unsigned posicion_en_bytes =
        tamanio_pagina*cache->entradas[indice_entrada].indice_a_contenido;

    return ((uint8_t*)cache->paginas)+posicion_en_bytes;
}
