/*#include "pcb.h"
#include "hello.h"
#include <string.h>
#include <stdio.h>

const char* nombres_estados[] = {
    "NEW",
    "READY",
    "EXEC",
    "BLOCKED",
    "SUSP_BLOCKED",
    "SUSP_READY",
    "EXIT"
};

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

    // Porfa, no suban commits a main con errores de compilación. Aunque el código esté incompleto tiene
    // que compilar para que podamos testear mediante la compilación y ejecución de los programas.
    // Pueden comentar el código que todavía no funciona o poner "placeholders". Gracias.

    //nuevo_pcb->timestamp_entrada_estado = temporal_gettime();
    nuevo_pcb->estado_actual = ESTADO_NEW;
    log_info(logger, "## (%d) Se crea el proceso - Estado: NEW", nuevo_pcb->pid);

    return nuevo_pcb;
}

void cambiar_estado(PCB* pcb, EstadoProceso nuevo_estado, long tiempo) {

    // Porfa, no suban commits a main con errores de compilación. Aunque el código esté incompleto tiene
    // que compilar para que podamos testear mediante la compilación y ejecución de los programas.
    // Pueden comentar el código que todavía no funciona o poner "placeholders". Gracias.

    if (pcb->estado_actual != nuevo_estado) { //Si el estado actual es distinto del nuevo estado, actualizamos las métricas
        //char* timestamp_salida_estado = temporal_gettime();
        //long tiempo = temporal_difference_en_milisegundos(pcb->timestamp_entrada_estado, timestamp_salida_estado);

        pcb->metricas_estado[pcb->estado_actual]++;
        pcb->metricas_tiempo[pcb->estado_actual] += tiempo;

        free(pcb->timestamp_entrada_estado);
        //pcb->timestamp_entrada_estado = timestamp_salida_estado;

        log_info(logger, "## (%d) Pasa del estado: %s al estado: %s ", pcb->pid, nombres_estados[pcb->estado_actual], nombres_estados[nuevo_estado]);
    }
    pcb->estado_actual = nuevo_estado; //Actualizamos el estado en el que estaba al nuevo estado
}

//Registramos las metricas de estado en el logger:
void loggear_metricas_estado(PCB* pcb) {
    char buffer[512]; //Un buffer para armar el string completo
    int offset = 0;

    offset += sprintf(buffer + offset, "## (%d) - Metricas de estado: ", pcb->pid);

    for (int i = 0; i < CANT_ESTADOS; i++) {
        offset += sprintf(buffer + offset, "%s (%d) (%ld)",
                          nombres_estados[i],
                          pcb->metricas_estado[i],
                          pcb->metricas_tiempo[i]);
        if (i < CANT_ESTADOS - 1) {
            offset += sprintf(buffer + offset, ", ");
        }
    }

    log_info(logger, "%s", buffer);
}

//Liberamos la memoria reservada para el PCB:
void destruir_pcb(PCB* pcb) {
    if (pcb != NULL) {
        free(pcb->timestamp_entrada_estado);
        free(pcb);
     }
}

//Generamos un PID unico para cada PCB que se crea:
int generar_pid() {
    static int ultimo_pid = 0;
    return ++ultimo_pid;
}

//Serializamos el PCB
t_buffer* serializar_pcb(PCB* pcb) {
    t_buffer* buffer = malloc(sizeof(t_buffer)); //Reservamos memoria para el struct t_buffer
    int timestamp_length = strlen(pcb->timestamp_entrada_estado) + 1; //+1 por el '\0'

    //Calculamos el tamaño total del stream:
    buffer->size = sizeof(int) * 2             //pid + program_counter
                 + sizeof(int) * CANT_ESTADOS  //metricas_estado
                 + sizeof(long) * CANT_ESTADOS //metricas_tiempo
                 + sizeof(int);                //estado_actual (es un int por enum)
                 +timestamp_length;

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

    memcpy((char*)buffer->stream + buffer->offset, &(timestamp_length), sizeof(int));
    buffer->offset += sizeof(int);

    memcpy(buffer->stream + buffer->offset, pcb->timestamp_entrada_estado, timestamp_length);
    buffer->offset += timestamp_length;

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

    int timestamp_length = 0;
    memcpy(&timestamp_length, stream, sizeof(int));
    stream += sizeof(int);

    pcb->timestamp_entrada_estado = malloc(timestamp_length);
    memcpy(pcb->timestamp_entrada_estado, stream, timestamp_length);

    free(buffer->stream);
    free(buffer);

    return pcb;
<<<<<<< Updated upstream
}
=======
}*/
>>>>>>> Stashed changes
