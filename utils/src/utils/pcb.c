#include "pcb.h"

#include <utils/base.h>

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

// Registramos las metricas de estado en el logger:
void loggear_metricas_estado(const PCB* pcb) {
    char buffer[512]; // Un buffer para armar el string completo
    unsigned offset = 0;

    // sNprintf para evitar los "buffer overflow"
    offset += snprintf(buffer + offset, sizeof(buffer)-offset, "## (%d) - Metricas de estado: ", pcb->proceso.pid);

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

    t_tamanio size = sizeof(pcb->proceso.pid)
                   + sizeof(pcb->proceso.pc)
                   + sizeof(pcb->metricas_estado)
                   + sizeof(pcb->metricas_tiempo)
                   + sizeof(pcb->timestamp_entrada_estado)
                   + sizeof(pcb->estado_actual);

    uint8_t *const stream = malloc_o_abort(size); // Reservamos memoria para el stream

    t_tamanio offset = 0; // Inicializamos el offset para desplazarnos dentro del stream a medida que copiamos los datos

    // Se copian los datos en el stream y se avanza con el offset:
    agregar_bytes_al_stream(stream, &offset, &pcb->proceso.pid, sizeof(pcb->proceso.pid));
    agregar_bytes_al_stream(stream, &offset, &pcb->proceso.pc, sizeof(pcb->proceso.pc));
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

    t_tamanio offset = 0;
    tomar_bytes_del_stream(buffer->stream, &offset, &pcb->proceso.pid, sizeof(pcb->proceso.pid));
    tomar_bytes_del_stream(buffer->stream, &offset, &pcb->proceso.pc, sizeof(pcb->proceso.pc));
    tomar_bytes_del_stream(buffer->stream, &offset, &pcb->metricas_estado, sizeof(pcb->metricas_estado));
    tomar_bytes_del_stream(buffer->stream, &offset, &pcb->metricas_tiempo, sizeof(pcb->metricas_tiempo));
    tomar_bytes_del_stream(buffer->stream, &offset, &pcb->timestamp_entrada_estado, sizeof(pcb->timestamp_entrada_estado));
    tomar_bytes_del_stream(buffer->stream, &offset, &pcb->estado_actual, sizeof(pcb->estado_actual));

    free(buffer->stream);
    free(buffer);
    return pcb;
}
