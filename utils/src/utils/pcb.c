#include "pcb.h"
#include "hello.h"
#include <string.h> 
#include <stdio.h>

PCB* crear_pcb(int pid) {
    PCB* nuevo_pcb = malloc(sizeof(PCB)); //Le asignamos memoria al PCB del nuevo proceso y se tiene que liberar al finalizar un proceso

    if (nuevo_pcb == NULL) {
      log_error(logger, "Error al crear el PCB: %s", strerror(errno));
        abort();
    }

    nuevo_pcb->pid = pid; //Asignamos al PCB del nuevo proceso un pid
    nuevo_pcb->program_counter = 0; //Inicializás el contador del PCB en 0

    //Inicializamos métricas en 0:
    memset(nuevo_pcb->metricas_estado, 0, sizeof(int) * CANT_ESTADOS);
    memset(nuevo_pcb->metricas_tiempo, 0, sizeof(long) * CANT_ESTADOS);

    //Inicializamos el estado del PCB en New:
    nuevo_pcb->estado_actual = ESTADO_NEW;
    log_info(logger, "## (%d) Se crea el proceso - Estado: NEW", pcb->pid);

    return nuevo_pcb;
}

void cambiar_estado(PCB* pcb, EstadoProceso nuevo_estado, long tiempo) {
    if (pcb->estado_actual != nuevo_estado) { //Si el estado actual es distinto del nuevo estado, actualizamos las métricas
    
        pcb->metricas_estado[pcb->estado_actual]++;
        pcb->metricas_tiempo[pcb->estado_actual] += tiempo;

    }

    pcb->estado_actual = nuevo_estado; //Actualizamos el estado en el que estaba al nuevo estado
}

//Registramos todo en el logger:
void loggear_pcb(PCB* pcb, t_log* logger) {
    log_info(logger, "PID: %d | PC: %d | Estado actual: %d", pcb->pid, pcb->program_counter, pcb->estado_actual);
    for (int i = 0; i < CANT_ESTADOS; i++) {
        log_info(logger, "Estado %d: veces=%d, tiempo=%ld ms",
                 i, pcb->metricas_estado[i], pcb->metricas_tiempo[i]);
    }
}

//Liberamos la memoria reservada para el PCB:
void destruir_pcb(PCB* pcb) {
    free(pcb);
}

//Generamos un PID unico para cada PCB que se crea:
int generar_pid() {
    static int ultimo_pid = 0;
    return ++ultimo_pid;
}

//Serializamos el PCB
t_buffer* serializar_pcb(PCB* pcb) {
    t_buffer* buffer = malloc(sizeof(t_buffer)); //Reservamos memoria para el struct t_buffer

    //Calculamos el tamaño total del stream:
    buffer->size = sizeof(int) * 2             //pid + program_counter
                 + sizeof(int) * CANT_ESTADOS  //metricas_estado
                 + sizeof(long) * CANT_ESTADOS //metricas_tiempo
                 + sizeof(int);                //estado_actual (es un int por enum)

    buffer->stream = malloc(buffer->size);  //Reservamos memoria para el stream
    buffer->offset = 0;  //Inicializamos el offset para desplazarnos dentro del stream a medida que copiamos los datos

    //Se copian los datos en el stream y se avanza con el offset:
    memcpy((char*)buffer->stream + buffer->offset, &(pcb->pid), sizeof(int));
    buffer->offset += sizeof(int);

    memcpy((char*)buffer->stream + buffer->offset, &(pcb->program_counter), sizeof(int));
    buffer->offset += sizeof(int);

    memcpy((char*)buffer->stream + buffer->offset, pcb->metricas_estado, sizeof(int) * CANT_ESTADOS);
    buffer->offset += sizeof(int) * CANT_ESTADOS;

    memcpy((char*)buffer->stream + buffer->offset, pcb->metricas_tiempo, sizeof(long) * CANT_ESTADOS);
    buffer->offset += sizeof(long) * CANT_ESTADOS;

    memcpy((char*)buffer->stream + buffer->offset, &(pcb->estado_actual), sizeof(int)); //Se pone sizeof(int) porque el estado_actual es un numero dado por enum
    buffer->offset += sizeof(int);

    return buffer;
}

//Deserializamos el PCB:
PCB* deserializar_pcb(t_buffer* buffer) {
    PCB* pcb = malloc(sizeof(PCB));
    void* stream = buffer->stream;

    memcpy(&(pcb->pid), stream, sizeof(int));
    stream += sizeof(int);

    memcpy(&(pcb->program_counter), stream, sizeof(int));
    stream += sizeof(int);

    memcpy(&(pcb->metricas_estado), stream, sizeof(int) * CANT_ESTADOS);
    stream += sizeof(int) * CANT_ESTADOS;

    memcpy(&(pcb->metricas_tiempo), stream, sizeof(long) * CANT_ESTADOS);
    stream += sizeof(long) * CANT_ESTADOS;

    memcpy(&(pcb->estado_actual), stream, sizeof(int)); //Se pone sizeof(int) porque el estado_actual es un numero dado por enum

    free(buffer->stream);
    free(buffer);  

    return pcb;
}