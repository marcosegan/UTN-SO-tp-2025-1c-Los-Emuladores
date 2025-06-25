#include "tlb.h"

void inicializar_tlb(
        TLB *restrict tlb, t_config *restrict config, const char *archivo_cfg)
{
    tlb->n_entradas = atol(config_get_string_value(config, "ENTRADAS_TLB"));
    tlb->entradas = calloc_o_abort(tlb->n_entradas, sizeof(EntradaTLB));
    tlb->n_entradas_en_uso = 0;

    const char *algoritmo_reemplazo = config_get_string_value(config, "REEMPLAZO_TLB");
    // Por qué tan tryhard
    static const char *str_algoritmos_aceptados[] = { "FIFO", "LRU" };
    static const AlgoritmoDeReemplazoPagina enum_algoritmos_aceptados[]
        = { ALG_TLB_FIFO, ALG_TLB_LRU };

    bool encontrado = false;
    for (unsigned i = 0; i < TAMANIO_ARRAY(str_algoritmos_aceptados); i++) {
        if (!strcmp(algoritmo_reemplazo, str_algoritmos_aceptados[i])) {
            tlb->algoritmo = enum_algoritmos_aceptados[i];
            encontrado = true;
            break;
        }
    }
    if (!encontrado) {
        log_error(logger,
                "%s: Valor desconocido: REEMPLAZO_TLB=%s",
                archivo_cfg, algoritmo_reemplazo
                );
        exit(EXIT_FAILURE);
    }
}

void destruir_tlb(TLB *tlb) {
    free(tlb->entradas);
    tlb->entradas = NULL;
}

t_direccion tlb_hit(TLB *tlb, unsigned indice_entrada, int64_t timestamp) {
    // Si es FIFO, simplemente ignoro este campo
    tlb->entradas[indice_entrada].lru_tiempo_ultimo_uso = timestamp;

    return tlb->entradas[indice_entrada].marco;
}

static unsigned tiempo_minimo(const TLB *tlb) {

    assert(tlb->n_entradas_en_uso != 0);

    unsigned i_min = 0;

    // Algún valor que sea pequeñísimo (?)
    // TODO: ¿Cuál es el mínimo timestamp?
    int64_t t_min = 0;

    for (unsigned i = 0; i < tlb->n_entradas_en_uso; i++) {
        const int64_t t = tlb->entradas[i].lru_tiempo_ultimo_uso;
        if (t < t_min) {
            t_min = t;
            i_min = i;
        }
    }
    return i_min;
}

static void fifo_miss(TLB *tlb, t_direccion pagina, t_direccion marco) {
    const unsigned indice_libre = tlb->fifo_proxima_entrada_libre;
    tlb->entradas[indice_libre].pagina = pagina;
    tlb->entradas[indice_libre].marco = marco;
    tlb->fifo_proxima_entrada_libre = (indice_libre+1) % (tlb->n_entradas);
}

static void lru_miss(TLB *tlb, t_direccion pagina, t_direccion marco, int64_t timestamp) {

    unsigned indice_libre;

    if (tlb->n_entradas_en_uso == 0)
        indice_libre = 0;
    else
        indice_libre = tiempo_minimo(tlb);

    tlb->entradas[indice_libre].pagina = pagina;
    tlb->entradas[indice_libre].marco = marco;
    tlb->entradas[indice_libre].lru_tiempo_ultimo_uso = timestamp;
}

void tlb_miss(TLB *tlb, t_direccion pagina, t_direccion marco, int64_t timestamp) {
    if (tlb->algoritmo == ALG_TLB_FIFO)
        fifo_miss(tlb, pagina, marco);
    else
        lru_miss(tlb, pagina, marco, timestamp);

    if (tlb->n_entradas_en_uso != tlb->n_entradas)
        tlb->n_entradas_en_uso++;
}

unsigned buscar_en_tlb(const TLB *tlb, t_direccion n_pagina) {
    for (unsigned i = 0; i < tlb->n_entradas_en_uso; i++) {
        if (tlb->entradas[i].pagina == n_pagina) {
            return i;
        }
    }
    return TLB_MISS;
}
