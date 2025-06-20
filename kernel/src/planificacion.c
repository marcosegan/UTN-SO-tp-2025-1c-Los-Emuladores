#include <stdint.h>
#include <stdlib.h>
#include <commons/log.h>

#include "planificacion.h"

t_list* cola_new = NULL;
t_list* cola_ready = NULL;
t_list* cola_susp_ready = NULL;


//Iniciar planificación con ENTER:
void inicio_planificador_largo_plazo() {
    printf("Presione ENTER para iniciar el planificador de largo plazo...\n");
    getchar();
    log_info(logger, "Se inicia el planificador de largo plazo");
}

//Planificacion Largo Plazo:

void encolar_new_fifo(PCB *pcb) {
    if (cola_new == NULL) {
        cola_new = list_create();
    }
    list_add(cola_new, pcb);
}

void encolar_new_pmcp(PCB *pcb) {
    if (cola_new == NULL) {
        cola_new = list_create();
    }
    // Insertar pcb en cola_new ordenado por pcb->tamanio_proceso ascendente
    int index = 0;
    bool encontrado = false;
    for (; index < list_size(cola_new); index++) {
        PCB *pcb_actual = list_get(cola_new, index);
        if (pcb->tamanio_proceso < pcb_actual->tamanio_proceso) {
            encontrado = true;
            break;
        }
    }

    if (encontrado) {
        list_add_in_index(cola_new, index, pcb);
    } else {
        list_add(cola_new, pcb); // Al proceso que tenga el tamanio mas grande, agregarlo al final
    }
}

void mover_a_ready() {
     if (cola_new == NULL || list_is_empty(cola_new)) {
        return; //No hay procesos en NEW
    }

    if (cola_susp_ready != NULL && !list_is_empty(cola_susp_ready)) {
        log_info(logger, "No se puede mover procesos de NEW a READY porque la cola SUSP_READY no esta vacia");
        return;
    }

    // Intentamos mover procesos desde NEW a READY mientras haya espacio y procesos
    while (!list_is_empty(cola_new)) {
        PCB *pcb = list_get(cola_new, 0); //Agarramos el primer proceso de la cola de NEW

        if (consultar_espacio_en_memoria()) { // Verificamos si hay espacio en la memoria para este proceso (FALTA IMPLEMENTAR) deberia recibir (nuevo_pcb->tamanio_proceso = tamanio_proceso;)
            list_remove(cola_new, 0);

            if (cola_ready == NULL) {
                cola_ready = list_create();
            }

            cambiar_estado(pcb, ESTADO_READY);
            list_add(cola_ready, pcb);

        } else {
            log_info(logger, "No hay suficiente espacio en memoria para mover el proceso (%d)", pcb->proceso.pid);
            break;
        }
    }
}


//Planificacion Corto Plazo:

PCB* obtener_siguiente_ready() {
    if (cola_ready != NULL && list_size(cola_ready) > 0) {
        PCB* pcb = list_remove(cola_ready, 0); //Sacamos el primero (FIFO)
        return pcb;
    } else {
        return NULL;
    }
}

void planificar_corto_plazo_fifo(t_socket socket_dispatch, t_socket socket_kernel) {
    //Obtenemos el proximo proceso a ejecutar
    PCB* pcb = obtener_siguiente_ready();
    if (pcb == NULL) {
        log_info(logger, "No hay procesos en READY para planificar");
        return;
    }

    //Se cambia su estado a EXEC
    cambiar_estado(pcb, ESTADO_EXEC);

    //Enviar por socket_dispatch el PID y PC
    enviar_pcb_a_cpu(socket_dispatch, pcb);

    //Esperar respuesta del módulo CPU
    respuesta_cpu* respuesta = recibir_respuesta_de_cpu(socket_dispatch);

    // Paso 5: Reaccionar según motivo de finalización
    // devolucion_proceso es del Kernel o de la CPU??
    //devolucion_proceso(socket_kernel, respuesta, pcb);

    // Liberar si corresponde
    free(respuesta);
}
