#ifndef CPU_TLB_H_
#define CPU_TLB_H_

#include <utils/base.h>
#include <utils/comunicaciones.h>

#define TLB_MISS ((unsigned)-1)
#define ENTRADA_SIN_ASIGNAR ((t_direccion)-1)

typedef struct {
    t_direccion pagina;
    t_direccion marco;
    int64_t lru_tiempo_ultimo_uso;
} EntradaTLB;

typedef enum {
    // Ni de casualidad quiero que el valor indefinido no sea 0
    ALG_TLB_INDEFINIDO = 0,
    ALG_TLB_FIFO,
    ALG_TLB_LRU
} AlgoritmoDeReemplazoPagina;

typedef struct {
    unsigned n_entradas;
    unsigned n_entradas_en_uso;
    unsigned fifo_proxima_entrada_libre;
    AlgoritmoDeReemplazoPagina algoritmo;
    EntradaTLB *entradas;
} TLB;

void inicializar_tlb(TLB *restrict tlb, t_config *restrict config, const char *archivo_cfg);

/*
 * Busca una entrada que coincida con el número de página dado.
 * Retorna un índice hacia tlb->entradas, o TLB_MISS si no existe tal entrada.
 */
unsigned buscar_entrada_en_tlb(const TLB *tlb, t_direccion n_pagina);

// Reacciona a un TLB Hit. Retorna el número de marco correspondiente
t_direccion tlb_hit(TLB *tlb, unsigned indice_entrada, int64_t timestamp);

// Reacciona a un TLB Miss, aplicando el reemplazo necesario.
void tlb_miss(TLB *tlb, t_direccion pagina, t_direccion marco, int64_t timestamp);

#endif
