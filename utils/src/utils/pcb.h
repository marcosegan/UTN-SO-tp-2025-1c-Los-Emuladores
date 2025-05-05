#ifndef PCB_H
#define PCB_H

#include <stdint.h> 
#include <stdlib.h>

#include <commons/log.h>

#define CANT_ESTADOS 7

typedef enum {
    ESTADO_NEW,
    ESTADO_READY,
    ESTADO_EXEC,
    ESTADO_BLOCKED,
    ESTADO_SUSP_BLOCKED,
    ESTADO_SUSP_READY,
    ESTADO_EXIT
} EstadoProceso;

typedef struct {
    int pid;
    int program_counter;
    int metricas_estado[CANT_ESTADOS];     // Cantidad de veces que pasa por cada estado
    long metricas_tiempo[CANT_ESTADOS];    // Tiempo total que se queda en cada estado (en milisegundos)
    EstadoProceso estado_actual;
} PCB;

PCB* crear_pcb(int pid);

void loggear_pcb(PCB* pcb, t_log* logger);

#endif
