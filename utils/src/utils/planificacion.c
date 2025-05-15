#include <stdint.h>
#include <stdlib.h>
#include <commons/log.h>
#include "planificacion.h"

void encolar_new(PCB *pcb) {
    if (cola_new == NULL) {
        cola_new = list_create();
    }
    
    list_add(cola_new, pcb);
}

void mover_a_ready() {
    if (cola_new != NULL && list_size(cola_new) > 0) {
        if (hay_espacio_en_memoria()) {
            PCB *pcb = list_remove(cola_new, 0);
            pcb->estado_actual = 1;
            list_add(cola_ready, pcb);
            log_info(logger, "## (%d) Pasa del estado: NEW al estado: READY", pcb->pid);
        } else {
            log_info(logger, "No hay suficiente espacio en la memoria para mover el proceso");
        }
    }
}

