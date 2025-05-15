#ifndef PLANIFICACION_H
#define PLANIFICACION_H

#include <stdint.h>
#include <stdlib.h>
#include <commons/log.h>
#include "pcb.h"
#include "hello.h"

extern t_list *cola_new;  //Cola para los procesos en NEW
extern t_list *cola_ready;  //Cola para los procesos en READY

//Planificacion Largo Plazo:
void encolar_new(PCB *pcb);
void mover_a_ready();

//Planifiacion Corto Plazo:
PCB* obtener_siguiente_ready();
void planificador_corto_plazo_fifo();

#endif