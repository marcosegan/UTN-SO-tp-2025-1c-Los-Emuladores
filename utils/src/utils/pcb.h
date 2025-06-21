/*
 * Estructuras de datos y funciones relacionadas a la PCB que no son
 * específicas a un módulo en particular, sino que pueden ser utilizadas por
 * cualquiera (De todos modos creo que sólo van a exportarse a Kernel y CPU)
 *
 */
#ifndef PCB_H
#define PCB_H

#include <commons/log.h>
#include <commons/temporal.h>

#include <utils/base.h>
#include <utils/serializacion.h>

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

struct pid_y_pc {
    unsigned pid;
    unsigned pc;
};
typedef struct {
    // CPU recibe solamente el PID y el PC, el resto de la PCB no lo usa
    struct pid_y_pc proceso;

    // Datos "privados" del Kernel
    unsigned metricas_estado[CANT_ESTADOS];  // Cantidad de veces que pasa por cada estado
    int64_t metricas_tiempo[CANT_ESTADOS]; // Tiempo total que se queda en cada estado (en milisegundos)
    int64_t timestamp_entrada_estado; // Momento en el que el proceso entro en el estado actual (Su usa para mediciones de tiempo)
    t_temporal *temporizador; // No sé dónde poner esto ni si haría falta serializarlo pero estoy
                              // seguro que en algún lado tiene que ir
    EstadoProceso estado_actual;
    unsigned tamanio_proceso; // Para los algoritmos de planificacion
    double estimacion_rafaga;// Para SJF
    double rafaga_real_anterior;// Para SJF

} PCB;

// Asocia una string a cada estado para darle un nombre. Tiene un assert para pescar bugs
const char *nombre_estado(EstadoProceso estado);

// Registra las métricas del PCB en el logger
void loggear_metricas_estado(const PCB* pcb);

/*
 * Uso:
 *
 *  t_buffer *buffer = serializar_pcb(&pcb);
 *  (...)
 *  free(buffer->stream);
 *  free(buffer);
 *
 */
t_buffer* serializar_pcb(PCB* pcb);
PCB* deserializar_pcb(t_buffer* buffer);

#endif
