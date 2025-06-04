/*
 * Declaraciones relacionadas a la PCB que sólamente se usan dentro del Kernel
 */
#ifndef KERNEL_PCB_H_
#define KERNEL_PCB_H_

#include <utils/pcb.h>

// Se crea un PCB
PCB* crear_pcb_kernel(int pid);

// Libera la memoria reservada para un PCB
void destruir_pcb_kernel(PCB* pcb);

// Actualiza el estado del proceso
void cambiar_estado(PCB* pcb, EstadoProceso nuevo_estado, long tiempo);

// Genera un PID unico para cada PCB nuevo
int generar_pid();

#endif
