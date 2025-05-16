/*#include <stdint.h>
#include <stdlib.h>
#include <commons/log.h>
#include "planificacion.h"

// Porfa, no suban commits a main con errores de compilación. Aunque el código esté incompleto tiene
// que compilar para que podamos testear mediante la compilación y ejecución de los programas.
// Pueden comentar el código que todavía no funciona o poner "placeholders". Gracias.
bool hay_espacio_en_memoria(PCB *pcb)
{
    return true;
}

t_list* cola_new = NULL;
t_list* cola_ready = NULL;

//Iniciar planificación con ENTER:
void inicio_planificador_largo_plazo() {
    printf("Presione ENTER para iniciar el planificador de largo plazo...\n");
    getchar();
    log_info(logger, "Se inicia el planificador de largo plazo");
}

//Planificacion Largo Plazo:

void encolar_new(PCB *pcb) {
    if (cola_new == NULL) {
        cola_new = list_create();
    }

    list_add(cola_new, pcb);
}

void mover_a_ready() {
    if (cola_new != NULL && list_size(cola_new) > 0) {
        PCB *pcb = list_get(cola_new, 0); //Agarramos el primer proceso de la cola de NEW

        if (hay_espacio_en_memoria(pcb)) { //Verificamos si hay espacio en la memoria para este proceso (FALTA IMPLEMENTAR)
            list_remove(cola_new, 0);

             if (cola_ready == NULL) {
                cola_ready = list_create();
             }

             // Porfa, no suban commits a main con errores de compilación. Aunque el código esté incompleto tiene
             // que compilar para que podamos testear mediante la compilación y ejecución de los programas.
             // Pueden comentar el código que todavía no funciona o poner "placeholders". Gracias.
             long tiempo_placeholder = -1;

             cambiar_estado(pcb, ESTADO_READY, tiempo_placeholder); // Usamos la función que actualiza estado, métricas y logs
             list_add(cola_ready, pcb);

        } else {
            log_info(logger, "No hay suficiente espacio en memoria para mover el proceso (%d)", pcb->pid);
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

    // Porfa, no suban commits a main con errores de compilación. Aunque el código esté incompleto tiene
    // que compilar para que podamos testear mediante la compilación y ejecución de los programas.
    // Pueden comentar el código que todavía no funciona o poner "placeholders". Gracias.
    long tiempo_placeholder = -1;

    //Se cambia su estado a EXEC
<<<<<<< Updated upstream
    cambiar_estado(proceso, ESTADO_EXEC, tiempo_placeholder);
=======
    cambiar_estado(pcb, ESTADO_EXEC);
>>>>>>> Stashed changes

    //Enviar por socket_dispatch el PID y PC
    enviar_pcb_a_cpu(socket_dispatch, pcb);

    //Esperar respuesta del módulo CPU
    respuesta_cpu* respuesta = recibir_respuesta_de_cpu(socket_dispatch);

    // Paso 5: Reaccionar según motivo de finalización
    devolucion_proceso(respuesta, pcb);

    // Liberar si corresponde
<<<<<<< Updated upstream
    free(respuesta);*/
}
=======
    free(respuesta);
}*/
>>>>>>> Stashed changes
