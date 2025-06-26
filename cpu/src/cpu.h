/*
 * Acá se define una suerte de "Objeto" para la CPU, que contiene todo su estado.
 */
#ifndef CPU_H_
#define CPU_H_

#include <utils/base.h>
#include <utils/comunicaciones.h> // OpcionesDePaginacion
#include <utils/pcb.h> // struct pid_y_pc
#include <utils/sockets.h>

#include "tlb.h"
#include "cache.h"

typedef struct {
    unsigned identificador;
    struct pid_y_pc ejecucion;
    t_socket socket_kernel, socket_memoria;
    OpcionesDePaginacion paginacion;
    CacheDePaginas cache;
    TLB tlb;
    t_temporal *timer;
} CPU;

#endif
