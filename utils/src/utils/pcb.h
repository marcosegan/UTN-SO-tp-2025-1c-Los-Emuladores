#ifndef PCB_H
#define PCB_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <commons/log.h>
#include <commons/temporal.h>

// Los enums siempre son int, comienzan en 0 (salvo que se les asigne
// explícitamente un valor inicial) y van incrementando de a 1
typedef enum {
    ESTADO_NEW,
    ESTADO_READY,
    ESTADO_EXEC,
    ESTADO_BLOCKED,
    ESTADO_SUSP_BLOCKED,
    ESTADO_SUSP_READY,
    ESTADO_EXIT,
    CANT_ESTADOS
} EstadoProceso;

typedef struct {
    unsigned pid;
    unsigned program_counter;
    unsigned metricas_estado[CANT_ESTADOS];  // Cantidad de veces que pasa por cada estado
    int64_t metricas_tiempo[CANT_ESTADOS]; // Tiempo total que se queda en cada estado (en milisegundos)
    int64_t timestamp_entrada_estado; // Momento en el que el proceso entro en el estado actual (Su usa para mediciones de tiempo)
    t_temporal *temporizador; // No sé dónde poner esto ni si haría falta serializarlo pero estoy
                              // seguro que en algún lado tiene que ir
    EstadoProceso estado_actual;
} PCB;

// Struct para serializar el PCB:
typedef struct {
    uint32_t size; // Cuántos bytes tendrá el buffer
    void* stream;  // Buffer real con los datos
} t_buffer;

const char *nombre_estado(EstadoProceso estado);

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
