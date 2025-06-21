/*
 * Acá se define una suerte de "Objeto" para la CPU, que contiene todo su estado.
 */
#ifndef CPU_H_
#define CPU_H_

#include <utils/base.h>
#include <utils/pcb.h> // struct pid_y_pc
#include <utils/sockets.h>

#include "tlb.h"

typedef struct {
    unsigned identificador;
    struct pid_y_pc ejecucion;
    t_socket socket_kernel, socket_memoria;
    uint32_t niveles_paginas;
    TLB tlb;
} CPU;

#endif
