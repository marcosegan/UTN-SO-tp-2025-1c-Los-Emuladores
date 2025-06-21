#include "kernel_pcb.h"

#include <utils/hello.h>

PCB* crear_pcb(unsigned pid, unsigned tamanio_proceso, double estimacion_inicial) {
    PCB* nuevo_pcb = malloc(sizeof(PCB)); // Le asignamos memoria al PCB del nuevo proceso y se tiene que liberar al finalizar un proceso

    if (nuevo_pcb == NULL) {
        log_error(logger, "Error al crear el PCB: %s", strerror(errno));
        abort();
    }

    nuevo_pcb->proceso.pid = pid; //Asignamos al PCB del nuevo proceso un pid
    nuevo_pcb->proceso.pc = 0; //Inicializás el contador del PCB en 0
    nuevo_pcb->tamanio_proceso = tamanio_proceso;
    nuevo_pcb->estimacion_rafaga = estimacion_inicial;
    nuevo_pcb->rafaga_real_anterior = 0;

    // Inicializamos métricas en 0:
    memset(&nuevo_pcb->metricas_estado, 0, sizeof(nuevo_pcb->metricas_estado));
    memset(&nuevo_pcb->metricas_tiempo, 0, sizeof(nuevo_pcb->metricas_tiempo));

    // Inicializamos el estado del PCB en New:

    nuevo_pcb->temporizador = temporal_create();
    if (nuevo_pcb->temporizador == NULL)
        abort();
    nuevo_pcb->timestamp_entrada_estado = temporal_gettime(nuevo_pcb->temporizador);

    nuevo_pcb->estado_actual = ESTADO_NEW;
    log_info(logger, "## (%d) Se crea el proceso - Estado: NEW", nuevo_pcb->proceso.pid);

    return nuevo_pcb;
}

// Liberamos la memoria reservada para el PCB:
void destruir_pcb(PCB* pcb) {
    if (pcb != NULL) {
        temporal_destroy(pcb->temporizador);
    }
    // free(NULL) no hace nada, según el estándar de C.
    free(pcb);
    pcb = NULL;
}

void cambiar_estado(PCB* pcb, EstadoProceso nuevo_estado) {

    if (pcb->estado_actual != nuevo_estado) { //Si el estado actual es distinto del nuevo estado, actualizamos las métricas

        int64_t timestamp_salida_estado = temporal_gettime(pcb->temporizador);

        //int64_t tiempo = temporal_diff(timestamp_salida_estado, pcb->timestamp_entrada_estado);
        int64_t tiempo = timestamp_salida_estado - pcb->timestamp_entrada_estado;

        pcb->metricas_estado[pcb->estado_actual]++;
        pcb->metricas_tiempo[pcb->estado_actual] += tiempo;

        pcb->timestamp_entrada_estado = timestamp_salida_estado;

        log_info(logger, "## (%d) Pasa del estado: %s al estado: %s ", pcb->proceso.pid, nombre_estado(pcb->estado_actual), nombre_estado(nuevo_estado));
    }
    pcb->estado_actual = nuevo_estado; //Actualizamos el estado en el que estaba al nuevo estado
}


// Generamos un PID unico para cada PCB que se crea:
unsigned generar_pid() {
    static unsigned ultimo_pid = 0;
    return ++ultimo_pid;
}
