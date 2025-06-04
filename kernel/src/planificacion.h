#ifndef PLANIFICACION_H
#define PLANIFICACION_H

#include <stdint.h>
#include <stdlib.h>

#include <commons/log.h>

#include <utils/comunicaciones.h>
#include <utils/hello.h>

#include "kernel_pcb.h"

extern t_list *cola_new;  //Cola para los procesos en NEW
extern t_list *cola_ready;  //Cola para los procesos en READY

//Planificacion Largo Plazo:
void encolar_new(PCB *pcb);
void mover_a_ready();

//Planifiacion Corto Plazo:
PCB* obtener_siguiente_ready();
void planificar_corto_plazo_fifo(t_socket socket_dispatch, t_socket socket_kernel);

#endif
