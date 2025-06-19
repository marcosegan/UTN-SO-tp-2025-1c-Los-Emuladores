#include "comunicaciones.h"

#include <utils/base.h>
#include <utils/serializacion.h>

#include <commons/log.h>

// Esta config no se carga nunca, salvo que quitemos la config creada en el main() de todos los módulos
t_config* config;

void enviar_respuesta_cpu(t_socket socket_kernel, respuesta_cpu* respuesta);
void manejar_devolucion_proceso(respuesta_cpu *respuesta, PCB *pcb) {}
void encolar_ready(PCB *pcb) {}

//Enviar y Recibir PCBs:

void enviar_pcb(t_socket socket_conexion, PCB* pcb) {
    t_buffer* buffer = serializar_pcb(pcb);

    // Armamos el paquete con el código de operación correspondiente:
    uint8_t codigo_operacion = OP_PCB;

    unsigned tamanio_total = sizeof(codigo_operacion)
                           + sizeof(buffer->size)
                           + buffer->size;

    uint8_t *a_enviar = malloc_o_abort(tamanio_total);

    // Serializamos
    t_tamanio offset = 0;
    agregar_bytes_al_stream(a_enviar, &offset, &codigo_operacion, sizeof(codigo_operacion));
    agregar_bytes_al_stream(a_enviar, &offset, &buffer->size, sizeof(buffer->size));
    agregar_bytes_al_stream(a_enviar, &offset, buffer->stream, buffer->size);

    //Enviamos el paquete:
    enviar_bytes(socket_conexion, a_enviar, tamanio_total);
    free(a_enviar);

    free(buffer->stream);
    free(buffer);
}

PCB* recibir_pcb(t_socket socket_conexion) {

    t_paquete paquete;
    paquete.buffer = malloc_o_abort(sizeof(t_buffer));

    //Recibimos el OP:
    recibir_bytes(socket_conexion, &(paquete.codigo_operacion), sizeof(uint8_t));

    //Recibimos tamaño del buffer:
    recibir_bytes(socket_conexion, &(paquete.buffer->size), sizeof(t_tamanio));

    //Recibimos el contenido del buffer (stream):
    paquete.buffer->stream = malloc(paquete.buffer->size);
    recibir_bytes(socket_conexion, paquete.buffer->stream, paquete.buffer->size);

    PCB* pcb = NULL; //Inicializamos el PCB "vacio"

    if (paquete.codigo_operacion == OP_PCB) {
        pcb = deserializar_pcb(paquete.buffer); //Llenamos el PCB vacio con el PCB que enviamos
    } else {
        log_error(logger, "Codigo de operacion no reconocido: %d", paquete.codigo_operacion);
    }

    free(paquete.buffer->stream);
    free(paquete.buffer);

    return pcb;
}

//Comunicacion Kernel-CPU:

void enviar_pcb_a_cpu(t_socket socket_dispatch, PCB* pcb) {
    log_info(logger, "Enviando PCB (%d) a CPU para ejecucion", pcb->proceso.pid);
    enviar_pcb(socket_dispatch, pcb);
}

respuesta_cpu* recibir_respuesta_de_cpu(t_socket socket_dispatch) {
    uint8_t codigo_operacion;
    uint32_t pid;
    uint8_t motivo;

    //Recibir codigo de operación (1 = OP_RESPUESTA_CPU)
    recibir_bytes(socket_dispatch, &codigo_operacion, sizeof(uint8_t));

    if (codigo_operacion != OP_RESPUESTA_CPU) {
        log_error(logger, "Codigo de operación inesperado en respuesta CPU: %d", codigo_operacion);
        return NULL;
    }

    //Recibir PID
    recibir_bytes(socket_dispatch, &pid, sizeof(uint32_t));

    //Recibir motivo
    recibir_bytes(socket_dispatch, &motivo, sizeof(uint8_t));

    //Crear estructura respuesta_cpu
    respuesta_cpu* respuesta = malloc(sizeof(respuesta_cpu));
    respuesta->pid = pid;
    respuesta->motivo = (motivo_devolucion_proceso) motivo;

    return respuesta;
}

#if 0 // Esto lo hace el Kernel o el CPU?

void devolucion_proceso(t_socket socket_kernel, respuesta_cpu* respuesta, PCB* pcb) {
    if (respuesta == NULL || pcb == NULL) {
        log_error(logger, "Respuesta o PCB nulos en la devolucion");
        return;
    }

    long tiempo_placeholder = -1;

    switch (respuesta->motivo) {
        case MOTIVO_FIN:
            cambiar_estado(pcb, ESTADO_EXIT, tiempo_placeholder);
            log_info(logger, "Proceso %d finalizó correctamente.", pcb->proceso.pid);
            destruir_pcb(pcb);
            break;

        case MOTIVO_DESALOJO:
            cambiar_estado(pcb, ESTADO_READY, tiempo_placeholder);
            encolar_ready(pcb);  // función que encola el PCB en la cola READY
            log_info(logger, "Proceso %d fue desalojado y vuelve a READY.", pcb->proceso.pid);
            break;

        case MOTIVO_ERROR:
            cambiar_estado(pcb, ESTADO_EXIT, tiempo_placeholder);
            log_error(logger, "Proceso %d termino con error.", pcb->proceso.pid);
            destruir_pcb(pcb);
            break;

        default:
            log_error(logger, "Motivo desconocido recibido en devolucion_proceso.");
            break;
    }

     //Enviar respuesta al kernel:
    enviar_respuesta_cpu(socket_kernel, respuesta);
}
#endif

static void serializar_respuesta_y_cop(t_buffer *resultado, const respuesta_cpu *respuesta, uint8_t codigo_operacion) {

    const unsigned tamanio_total = sizeof(respuesta->pid)
                                 + sizeof(respuesta->motivo)
                                 + sizeof(codigo_operacion);
    uint8_t *buffer = malloc_o_abort(tamanio_total);

    unsigned offset = 0;
    agregar_bytes_al_stream(buffer, &offset, &codigo_operacion, sizeof(codigo_operacion));
    agregar_bytes_al_stream(buffer, &offset, &respuesta->pid, sizeof(respuesta->pid));
    agregar_bytes_al_stream(buffer, &offset, &respuesta->motivo, sizeof(respuesta->motivo));

    assert(offset <= tamanio_total);

    resultado->size = tamanio_total;
    resultado->stream = buffer;
}

void enviar_respuesta_cpu(t_socket socket_kernel, respuesta_cpu* respuesta) {
    t_buffer buffer_serializado;
    serializar_respuesta_y_cop(&buffer_serializado, respuesta, OP_RESPUESTA_CPU);
    enviar_bytes(socket_kernel, buffer_serializado.stream, buffer_serializado.size);
}
//Comunicacion Kernel-Memoria:

//Funcion que consulta a Memoria si hay espacio disponible para nuevos procesos
bool consultar_espacio_en_memoria(void) {
    // Leer la IP y el puerto de Memoria desde el archivo de configuración
    char* ip_memoria = config_get_string_value(config, "IP_MEMORIA");
    char* puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA");

    // Intentar conectarse a Memoria como cliente
    t_socket socket_memoria = crear_socket_cliente(ip_memoria, puerto_memoria);
    if (socket_memoria == -1) {
        log_error(logger, "No se pudo conectar con Memoria");
        return false;
    }

    //Enviar el opcode correspondiente a "preguntar si hay espacio"
    uint32_t opcode = OPCODE_HAY_ESPACIO;
    if (send(socket_memoria, &opcode, sizeof(uint32_t), 0) <= 0) {
        log_error(logger, "Fallo al enviar OPCODE_HAY_ESPACIO a Memoria");
        close(socket_memoria);  // Cerrar el socket por limpieza
        return false;
    }

    // Esperar la respuesta de Memoria: un solo byte (1 = hay espacio, 0 = no hay)
    uint8_t respuesta = 0;
    if (recv(socket_memoria, &respuesta, sizeof(uint8_t), 0) <= 0) {
        log_error(logger, "Fallo al recibir respuesta de Memoria.");
        close(socket_memoria);
        return false;
    }

    // Cerrar el socket después de la comunicación
    close(socket_memoria);

    // Loguear el resultado para debug
    log_info(logger, "Respuesta de Memoria: hay espacio = %s", respuesta ? "SI" : "NO");

    // Devolver true si hay espacio, false si no
    return respuesta == 1;
}


ssize_t recibir_pid_y_pc(t_socket socket, struct pid_y_pc *proceso) {

    uint8_t stream[sizeof(proceso->pid) + sizeof(proceso->pc)];

    ssize_t bytes_recibidos = recibir_bytes(socket, stream, sizeof(stream));
    if (bytes_recibidos == 0) {
        // Le defino al stream un estado de error (tal vez sirva para algo?)
        memset(stream, 0xff, sizeof(stream));
    }

    // Deserializar
    t_tamanio offset = 0;
    tomar_bytes_del_stream(stream, &offset, &proceso->pid, sizeof(proceso->pid));
    tomar_bytes_del_stream(stream, &offset, &proceso->pc, sizeof(proceso->pc));

    return bytes_recibidos;
}

void enviar_pid_y_pc(t_socket socket, const struct pid_y_pc *proceso)
{
    uint8_t stream[sizeof(proceso->pid) + sizeof(proceso->pc)];

    // Serializar
    t_tamanio offset = 0;
    agregar_bytes_al_stream(stream, &offset, &proceso->pid, sizeof(proceso->pid));
    agregar_bytes_al_stream(stream, &offset, &proceso->pc, sizeof(proceso->pc));

    enviar_bytes(socket, stream, sizeof(stream));
}
