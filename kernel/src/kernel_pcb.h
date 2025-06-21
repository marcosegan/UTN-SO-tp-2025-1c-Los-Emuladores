/*
 * Declaraciones relacionadas a la PCB que sÃ³lamente se usan dentro del Kernel
 */
#ifndef KERNEL_PCB_H_
#define KERNEL_PCB_H_

#include <utils/pcb.h>

// Se crea un PCB
PCB* crear_pcb(unsigned pid, unsigned tamanio_proceso, double estimacion_inicial);

// Libera la memoria reservada para un PCB
void destruir_pcb(PCB* pcb);

// Actualiza el estado del proceso
void cambiar_estado(PCB* pcb, EstadoProceso nuevo_estado);

// Genera un PID unico para cada PCB nuevo
unsigned generar_pid();

#endif