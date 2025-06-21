#ifndef COMUNICACIONES_H
#define COMUNICACIONES_H

#include "base.h"
#include "pcb.h"
#include "sockets.h"

#include <utils/serializacion.h>

// Para las direcciones de memoria
typedef uint64_t t_direccion;

//Enum que representa los distintos tipos de mensajes o estructuras que se pueden enviar.
//Cada código identifica un tipo de dato o solicitud distinta en el protocolo de comunicación.
typedef enum {
    OP_PCB, // Envío de un PCB
    OPCODE_HAY_ESPACIO,
    OP_RESPUESTA_CPU,
    OP_DEVOLUCION_PROCESO
} codigos_operacion;

typedef struct {
    uint8_t codigo_operacion;
    t_buffer* buffer;
} t_paquete;

//Enviar y Recibir PCBs:

void enviar_pcb(t_socket socket_conexion, PCB* pcb); //Arma y envia un paquete que contiene un PCB serializado

PCB* recibir_pcb(t_socket socket_conexion);

//Comunicacion Kernel-CPU:
typedef enum {
    MOTIVO_FIN,
    MOTIVO_DESALOJO,
    MOTIVO_ERROR
} motivo_devolucion_proceso;

typedef struct {
    uint32_t pid;
    motivo_devolucion_proceso motivo;
} respuesta_cpu;

void enviar_pcb_a_cpu(t_socket socket_dispatch, PCB* pcb);
bool consultar_espacio_en_memoria(void);

respuesta_cpu* recibir_respuesta_de_cpu(t_socket socket_dispatch);

// Esto lo hace el Kernel o el CPU?
//void devolucion_proceso(t_socket socket_kernel, respuesta_cpu* respuesta, PCB* pcb);

ssize_t recibir_pid_y_pc(t_socket socket, struct pid_y_pc *proceso);
void enviar_pid_y_pc(t_socket socket, const struct pid_y_pc *proceso);

typedef struct {
    uint32_t tamanio_pagina, entradas_por_tabla, cantidad_niveles;
} OpcionesDePaginacion;

#endif
