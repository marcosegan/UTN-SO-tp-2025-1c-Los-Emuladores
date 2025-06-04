#ifndef COMUNICACIONES_H
#define COMUNICACIONES_H

#include <stdint.h>
#include <stdlib.h>
#include <commons/log.h>
#include <utils/hello.h>
#include <utils/serializacion.h>
#include "pcb.h"
#include "sockets.h"

extern t_config* config;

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

void ciclo_instruccion(t_socket socket_kernel, t_socket socket_memoria); //Por ahora la usamos para probar

void devolucion_proceso(t_socket socket_kernel, respuesta_cpu* respuesta, PCB* pcb);

#endif
