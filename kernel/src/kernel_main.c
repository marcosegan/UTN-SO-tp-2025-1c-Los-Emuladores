#include <utils/base.h>
#include <utils/hello.h>
#include <utils/hilos.h>

#include <ctype.h>

#include "argumentos.h"
#include "kernel_pcb.h"

typedef struct {
    PCB *pcb;
    pthread_mutex_t mutex;
} CompartidosKernel;

//Se verifica que el String es un numero natural recorriendolo todo y verificando que este solo compuesto de numeros:
bool stringEsNumeroNatural(const char *str) {
    while(isdigit(*str)) {
        ++str;
    }
    if (*str != '\0')
        return false;
    return true;
}

// Esta función recibe el ID de la CPU que se conecta al Kernel, lo guarda  y lo muestra por log:
int handshake_inicial_cpu(t_socket socket_cpu) {
    unsigned identificador;

    char *orden = recibir_string(socket_cpu);
    if (orden == NULL)
        return -1;

    char *token = strtok(orden, " ");

    if (strcmp(token, "ID"))
        return -1;

    token = strtok(NULL, " \n");
    if (!stringEsNumeroNatural(token)) {
        log_error(logger, "identificador de CPU no válido: %s", token);
        return -1;
    }
    identificador = atoi(token);

    log_debug(logger, "CPU conectado - Identificador: %d", identificador);
    return identificador;
}

//Se ejecuta un hilo para atender a una CPU:
void *hilo_atender_cpu (void *arg) {
    HiloDeRespuesta *hilo = arg;
    CompartidosKernel *const compartido = hilo->datos_compartidos;

    unsigned identificador = handshake_inicial_cpu(hilo->cliente);
    if (identificador == -1) // ERROR
        goto limpieza;

    enviar_pid_y_pc(hilo->cliente, &compartido->pcb->proceso);

limpieza:
    close(hilo->cliente);
    return NULL;
}


void comunicacion_io(t_socket socket_io)
{
    char *nombre_dispositivo = recibir_string(socket_io);
    log_debug(logger, "I/O Conectado - Nombre: %s", nombre_dispositivo);

    int cantidad_de_peticiones = 2;

    for(int i = 0; i < cantidad_de_peticiones; i++) {
        char *peticion_de_ejemplo = "25000";
        enviar_string(socket_io, peticion_de_ejemplo);
        log_debug(logger, "Mensaje enviado a %s: %s", nombre_dispositivo, peticion_de_ejemplo);

        char *mensaje_fin = recibir_string(socket_io);
        log_debug(logger, "Mensaje recibido de %s: %s", nombre_dispositivo, mensaje_fin);
        free(mensaje_fin);
    }

    // Liberar toda la memoria
    free(nombre_dispositivo);
}

void *hilo_atender_io (void *arg) {
    HiloDeRespuesta *hilo = arg;
    comunicacion_io(hilo->cliente);
    close(hilo->cliente);
    return NULL;
}

void enviar_pseudocodigo(t_socket sock_memoria, const struct pid_y_pc *proceso, const char *filename)
{
    t_buffer contenidos = abrir_archivo_readonly(filename);
    enviar_string(sock_memoria, "PSEUDOCODIGO");
    enviar_pid_y_pc(sock_memoria, proceso);
    enviar_bytes_con_tamanio(sock_memoria, contenidos.stream, &contenidos.size);
    cerrar_archivo(&contenidos);
}


int main(int argc, char* argv[]) {

    struct argumentos args = procesar_argumentos(argc, argv);

    t_config *config = iniciar_config("kernel.cfg");
    iniciar_logger("kernel.log","KERNEL", config_get_string_value(config, "LOG_LEVEL"));
    log_debug(logger, "Módulo Kernel iniciado");

    CompartidosKernel compartido;
    compartido.pcb = crear_pcb(generar_pid(), args.tamanio_proceso, 1.0);
    pthread_mutex_init(&compartido.mutex, NULL);


    // Iniciar el servidor que recibe y atiende las conexiones de las CPU
    ServidorMultihilo servidor_cpu;
    { // Estoy usando llaves para limitar el alcance de la variable puerto_cpu, que solo se usa una vez
        char* puerto_cpu = config_get_string_value(config, "PUERTO_ESCUCHA_DISPATCH");
        servidor_cpu = (ServidorMultihilo) {
            .socket = crear_socket_servidor(puerto_cpu),
            .funcion_handler = hilo_atender_cpu,
            .datos_compartidos = &compartido
        };
    }
    crear_servidor_multihilo(&servidor_cpu);


    // Iniciar el servidor que recibe y atiende las conexiones de los dispositivos I/O
    ServidorMultihilo servidor_io;
    {
        char* puerto_io = config_get_string_value(config, "PUERTO_ESCUCHA_IO");
        servidor_io = (ServidorMultihilo) {
            .socket = crear_socket_servidor(puerto_io),
            .funcion_handler = hilo_atender_io
        };
    }
    crear_servidor_multihilo(&servidor_io);

    // Kernel como cliente de la Memoria
    t_socket socket_cliente_memoria;
    {
        char* ip_memoria = config_get_string_value(config, "IP_MEMORIA");
        char* puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA");
        socket_cliente_memoria = crear_socket_cliente(ip_memoria, puerto_memoria);
    }
    enviar_string(socket_cliente_memoria, "HOLA SOY KERNEL");

    // Cómo hacemos para llegar al socket de la CPU??
    //
    // Hay varias CPU conectadas, y hay que elegir una que esté libre.
    //
    // ¿¿Pero cómo??
    //
    // Semáforos, no?? :D

    enviar_pseudocodigo(socket_cliente_memoria, &compartido.pcb->proceso, args.archivo_pseudocodigo);

    // Esperar a que finalicen los hilos. Ellos deberían encargarse de cerrar sus
    // conexiones
    int error;
    error = pthread_join(servidor_cpu.hilo_principal, NULL);
    error = pthread_join(servidor_io.hilo_principal, NULL);

    destruir_pcb(compartido.pcb);
    pthread_mutex_destroy(&compartido.mutex);

    log_debug(logger, "Módulo Kernel finalizado");
    log_destroy(logger);
    config_destroy(config);
    return 0;
}
