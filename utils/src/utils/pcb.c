#include "pcb.h"
#include "hello.h"
#include <string.h>
#include <stdio.h>

#include <utils/wrappers.h>

#include <assert.h>

const char *nombre_estado(EstadoProceso estado) {

    // Para encontrar posibles bugs
    assert(0 <= estado && estado < CANT_ESTADOS);

    static const char* nombres_estados[] = {
        "NEW",
        "READY",
        "EXEC",
        "BLOCKED",
        "SUSP_BLOCKED",
        "SUSP_READY",
        "EXIT"
    };
    return nombres_estados[estado];
}

PCB* crear_pcb(int pid) {
    PCB* nuevo_pcb = malloc(sizeof(PCB)); // Le asignamos memoria al PCB del nuevo proceso y se tiene que liberar al finalizar un proceso

    if (nuevo_pcb == NULL) {
        log_error(logger, "Error al crear el PCB: %s", strerror(errno));
        abort();
    }

    nuevo_pcb->pid = pid; //Asignamos al PCB del nuevo proceso un pid
    nuevo_pcb->program_counter = 0; //Inicializás el contador del PCB en 0

    // Inicializamos métricas en 0:
    memset(&nuevo_pcb->metricas_estado, 0, sizeof(nuevo_pcb->metricas_estado));
    memset(&nuevo_pcb->metricas_tiempo, 0, sizeof(nuevo_pcb->metricas_tiempo));

    // Inicializamos el estado del PCB en New:

    nuevo_pcb->temporizador = temporal_create();
    if (nuevo_pcb->temporizador == NULL)
        abort();
    nuevo_pcb->timestamp_entrada_estado = temporal_gettime(nuevo_pcb->temporizador);

    nuevo_pcb->estado_actual = ESTADO_NEW;
    log_info(logger, "## (%d) Se crea el proceso - Estado: NEW", nuevo_pcb->pid);

    return nuevo_pcb;
}

void cambiar_estado(PCB* pcb, EstadoProceso nuevo_estado, long tiempo) {

    if (pcb->estado_actual != nuevo_estado) { //Si el estado actual es distinto del nuevo estado, actualizamos las métricas

        int64_t timestamp_salida_estado = temporal_gettime(pcb->temporizador);

        //int64_t tiempo = temporal_diff(timestamp_salida_estado, pcb->timestamp_entrada_estado);
        int64_t tiempo = timestamp_salida_estado - pcb->timestamp_entrada_estado;

        pcb->metricas_estado[pcb->estado_actual]++;
        pcb->metricas_tiempo[pcb->estado_actual] += tiempo;

        pcb->timestamp_entrada_estado = timestamp_salida_estado;

        log_info(logger, "## (%d) Pasa del estado: %s al estado: %s ", pcb->pid, nombre_estado(pcb->estado_actual), nombre_estado(nuevo_estado));
    }
    pcb->estado_actual = nuevo_estado; //Actualizamos el estado en el que estaba al nuevo estado
}

// Registramos las metricas de estado en el logger:
void loggear_metricas_estado(const PCB* pcb) {
    char buffer[512]; // Un buffer para armar el string completo
    unsigned offset = 0;

    // sNprintf para evitar los "buffer overflow"
    offset += snprintf(buffer + offset, sizeof(buffer)-offset, "## (%d) - Metricas de estado: ", pcb->pid);

    for (int i = 0; i < CANT_ESTADOS; i++) {
        offset += snprintf(buffer + offset, sizeof(buffer)-offset, "%s (%d) (%ld)",
                          nombre_estado(i),
                          pcb->metricas_estado[i],
                          pcb->metricas_tiempo[i]);
        if (i < CANT_ESTADOS - 1) {
            offset += snprintf(buffer + offset, sizeof(buffer)-offset, ", ");
        }
    }

    log_info(logger, "%s", buffer);
}

t_buffer* serializar_pcb(PCB* pcb) {
    t_buffer* buffer = malloc_o_abort(sizeof(t_buffer)); // Reservamos memoria para el struct t_buffer

    uint32_t size = sizeof(pcb->pid)
                  + sizeof(pcb->program_counter)
                  + sizeof(pcb->metricas_estado)
                  + sizeof(pcb->metricas_tiempo)
                  + sizeof(pcb->timestamp_entrada_estado)
                  + sizeof(pcb->estado_actual);

    uint8_t *const stream = malloc_o_abort(size); // Reservamos memoria para el stream

    uint32_t offset = 0; // Inicializamos el offset para desplazarnos dentro del stream a medida que copiamos los datos

    // Se copian los datos en el stream y se avanza con el offset:
    agregar_bytes_al_stream(stream, &offset, &pcb->pid, sizeof(pcb->pid));
    agregar_bytes_al_stream(stream, &offset, &pcb->program_counter, sizeof(pcb->program_counter));
    agregar_bytes_al_stream(stream, &offset, &pcb->metricas_estado, sizeof(pcb->metricas_estado));
    agregar_bytes_al_stream(stream, &offset, &pcb->metricas_tiempo, sizeof(pcb->metricas_tiempo));
    agregar_bytes_al_stream(stream, &offset, &pcb->timestamp_entrada_estado, sizeof(pcb->timestamp_entrada_estado));
    agregar_bytes_al_stream(stream, &offset, &pcb->estado_actual, sizeof(pcb->estado_actual));

    buffer->size = size;
    buffer->stream = stream;
    return buffer;
}

PCB* deserializar_pcb(t_buffer* buffer) {
    PCB* pcb = malloc_o_abort(sizeof(PCB));

    uint32_t offset = 0;
    tomar_bytes_del_stream(buffer->stream, &offset, &pcb->pid, sizeof(pcb->pid));
    tomar_bytes_del_stream(buffer->stream, &offset, &pcb->program_counter, sizeof(pcb->program_counter));
    tomar_bytes_del_stream(buffer->stream, &offset, &pcb->metricas_estado, sizeof(pcb->metricas_estado));
    tomar_bytes_del_stream(buffer->stream, &offset, &pcb->metricas_tiempo, sizeof(pcb->metricas_tiempo));
    tomar_bytes_del_stream(buffer->stream, &offset, &pcb->timestamp_entrada_estado, sizeof(pcb->timestamp_entrada_estado));
    tomar_bytes_del_stream(buffer->stream, &offset, &pcb->estado_actual, sizeof(pcb->estado_actual));

    free(buffer->stream);
    free(buffer);
    return pcb;
}
