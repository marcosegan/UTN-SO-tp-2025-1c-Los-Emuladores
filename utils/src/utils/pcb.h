#ifndef PCB_H
#define PCB_H

#include <stdint.h> 
#include <stdlib.h>
#include <commons/log.h>
#include <commons/temporal.h>
#include <string.h>

#define CANT_ESTADOS 7

extern const char* nombres_estados[];
typedef enum {
    ESTADO_NEW, // 0
    ESTADO_READY, // 1
    ESTADO_EXEC, // 2
    ESTADO_BLOCKED, // 3
    ESTADO_SUSP_BLOCKED, // 4
    ESTADO_SUSP_READY, // 5
    ESTADO_EXIT // 6
} EstadoProceso;

typedef struct {
    int pid;
    int program_counter;
    int metricas_estado[CANT_ESTADOS];  //Cantidad de veces que pasa por cada estado
    long metricas_tiempo[CANT_ESTADOS]; //Tiempo total que se queda en cada estado (en milisegundos)
    char* timestamp_entrada_estado; //Se guarda el momento en el que el proceso entro en el estado actual (Su usa para mediciones de tiempo)
    EstadoProceso estado_actual;
} PCB;

//Struct para serializar el PCB:
typedef struct {
    uint32_t size;   //Cuantos bytes tendra el buffer
    uint32_t offset; //Desplazamiento actual ((donde estamos escribiendo/leyendo dentro del stream)
    void* stream;    //buffer real con los datos
} t_buffer;

PCB* crear_pcb(int pid); //Se crea un PCB

void loggear_metricas_estado(PCB* pcb); //Registra las metricas del PCB en el logger

void cambiar_estado(PCB* pcb, EstadoProceso nuevo_estado, long tiempo); //Actualiza el estado del proceso

void destruir_pcb(PCB* pcb); //Libera la memoria reservada para un PCB

int generar_pid(); //Genera un PID unico para cada PCB nuevo

void actualizar_program_counter(PCB* pcb, int nuevo_pc); /*
El Kernel le pasa un PCB a la CPU, y esta despues de ejecutar una instruccion, actualiza el PC del PCB y se lo devuelve actualizado al Kernel
*/

t_buffer* serializar_pcb(PCB* pcb); //Serializa el PCB para poder enviarselo a la CPU

PCB* deserializar_pcb(t_buffer* buffer);

#endif