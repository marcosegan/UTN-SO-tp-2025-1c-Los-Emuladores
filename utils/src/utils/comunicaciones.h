#ifndef COMUNICACIONES_H
#define COMUNICACIONES_H

#include <stdint.h>
#include <stdlib.h>
#include <commons/log.h>
#include "pcb.h"
#include "sockets.h"

//Enum que representa los distintos tipos de mensajes o estructuras que se pueden enviar.
//Cada código identifica un tipo de dato o solicitud distinta en el protocolo de comunicación.
typedef enum {
    OP_PCB, // Envío de un PCB
} codigos_operacion;

typedef struct {
    uint8_t codigo_operacion;
    t_buffer* buffer;
} t_paquete;

void enviar_pcb(t_socket socket_conexion, PCB* pcb); //Arma y envia un paquete que contiene un PCB serializado

PCB* recibir_pcb(t_socket socket_conexion);

void enviar_pcb_a_cpu(t_socket socket_dispatch, PCB* pcb);

#endif