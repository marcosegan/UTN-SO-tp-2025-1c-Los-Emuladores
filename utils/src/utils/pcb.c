#include "pcb.h"
#include <string.h> 
#include <stdio.h>

PCB* crear_pcb(int pid) {
    PCB* nuevo_pcb = malloc(sizeof(PCB)); // Le asignamos memoria al PCB del nuevo proceso y se tiene que liberar al finalizar un proceso

    if (nuevo_pcb == NULL) {
    return NULL;
    }

    nuevo_pcb->pid = pid; //Asignamos al PCB del nuevo proceso un pid
    nuevo_pcb->program_counter = 0; //Inicializás el contador del PCB en 0

    // Inicializamos métricas en 0:
    memset(nuevo_pcb->metricas_estado, 0, sizeof(int) * CANT_ESTADOS);
    memset(nuevo_pcb->metricas_tiempo, 0, sizeof(long) * CANT_ESTADOS);

    return nuevo_pcb;
}

void cambiar_estado(PCB* pcb, EstadoProceso nuevo_estado, long tiempo) {
    if (pcb->estado_actual != nuevo_estado) { // Si el estado actual es distinto del nuevo estado, actualizamos las métricas
    
        pcb->metricas_estado[pcb->estado_actual]++;
        pcb->metricas_tiempo[pcb->estado_actual] += tiempo;

    }

    pcb->estado_actual = nuevo_estado; //Actualizamos el estado en el que estaba al nuevo estado
}



// Registramos todo en el logger
void loggear_pcb(PCB* pcb, t_log* logger) {
    log_info(logger, "PID: %d | PC: %d | Estado actual: %d", pcb->pid, pcb->program_counter, pcb->estado_actual);
    for (int i = 0; i < CANT_ESTADOS; i++) {
        log_info(logger, "Estado %d: veces=%d, tiempo=%ld ms",
                 i, pcb->metricas_estado[i], pcb->metricas_tiempo[i]);
    }
}
