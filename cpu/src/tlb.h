#ifndef CPU_TLB_H_
#define CPU_TLB_H_

#include <utils/base.h>

#define MARCO_NO_ENCONTRADO ((t_direccion)-1)
#define ENTRADA_SIN_ASIGNAR ((t_direccion)-1)

typedef uint64_t t_direccion;

typedef struct {
    t_direccion pagina;
    t_direccion marco;
} EntradaTLB;

typedef struct {
    EntradaTLB entradas[];
} TLB;

t_direccion buscar_en_tlb(t_direccion n_pagina, const TLB *tlb);
t_direccion init_tlb(TLB *tlb);
void insertar_en_tlb(TLB *tlb, t_direccion pagina, t_direccion marco);
void quitar_de_tlb(TLB *tlb, t_direccion pagina);

#endif
