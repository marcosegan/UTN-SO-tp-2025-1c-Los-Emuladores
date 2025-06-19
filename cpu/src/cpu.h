/*
 * Acá se define una suerte de "Objeto" para la CPU, que contiene todo su estado.
 */
#ifndef CPU_H_
#define CPU_H_

#include <utils/base.h>
#include <utils/pcb.h> // struct pid_y_pc
#include <utils/sockets.h>

typedef struct {
    unsigned identificador;
    t_socket socket_kernel, socket_memoria;
    struct pid_y_pc ejecucion;
} CPU;

#endif
