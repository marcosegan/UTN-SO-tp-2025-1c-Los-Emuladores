#include <stdint.h>
#include <stdlib.h>
#include <commons/log.h>
#include "comunicaciones.h"
#include "hello.h"

void enviar_pcb(t_socket socket_conexion, PCB* pcb) {
    t_buffer* buffer = serializar_pcb(pcb);  //Serializamos el PCB

    t_paquete* paquete = malloc(sizeof(t_paquete)); //Creamos el paquete con el código de operación correspondiente
    paquete->codigo_operacion = OP_PCB;
    paquete->buffer = buffer;

    //Armamos el paquete:
    int tamanio_total = sizeof(uint8_t) + sizeof(uint32_t) + buffer->size;
    void* a_enviar = malloc(tamanio_total);
    int offset = 0;

    memcpy((char*)a_enviar + offset, &(paquete->codigo_operacion), sizeof(uint8_t));
    offset += sizeof(uint8_t);

    memcpy((char*)a_enviar + offset, &(buffer->size), sizeof(uint32_t));
    offset += sizeof(uint32_t);

    memcpy((char*)a_enviar + offset, buffer->stream, buffer->size);

    //Enviamos el paquete:
    enviar_bytes(socket_conexion, a_enviar, tamanio_total); //Usamos la funcion enviar_bytes de sockets.c

    free(a_enviar);
    free(buffer->stream);
    free(buffer);
    free(paquete);
}

PCB* recibir_pcb(t_socket socket_conexion) {
    t_paquete* paquete = malloc(sizeof(t_paquete));
    paquete->buffer = malloc(sizeof(t_buffer));

    //Recibimos el OP:
    recibir_bytes(socket_conexion, &(paquete->codigo_operacion), sizeof(uint8_t));

    //Recibimos tamaño del buffer:
    recibir_bytes(socket_conexion, &(paquete->buffer->size), sizeof(uint32_t));

    //Recibimos el contenido del buffer (stream):
    paquete->buffer->stream = malloc(paquete->buffer->size);
    recibir_bytes(socket_conexion, paquete->buffer->stream, paquete->buffer->size);

    PCB* pcb = NULL; //Inicializamos el PCB "vacio"

    if (paquete->codigo_operacion == OP_PCB) {
        pcb = deserializar_pcb(paquete->buffer); //Llenamos el PCB vacio con el PCB que enviamos
    } else {
        log_error(logger, "Código de operación no reconocido: %d", paquete->codigo_operacion);
    }

    free(paquete->buffer->stream);
    free(paquete->buffer);
    free(paquete);

    return pcb;
}

void enviar_pcb_a_cpu(t_socket socket_dispatch, PCB* pcb) {
    log_info(logger, "Enviando PCB (%d) a CPU para ejecución", pcb->pid);
    enviar_pcb(socket_dispatch, pcb);
}