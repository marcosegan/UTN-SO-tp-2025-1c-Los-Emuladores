#include <utils/hello.h>
#include "mmu.h"

unsigned obtener_identificador(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s [identificador]\n", *argv);
        exit(1);
    }
    return atoi(argv[1]);
}

void enviar_identificador(t_socket destino, unsigned identificador)
{
    char *orden = string_from_format("ID %u\n", identificador);
    enviar_string(destino, orden);
    free(orden);
}

int main(int argc, char* argv[]) {

    unsigned identificador = obtener_identificador(argc, argv);

    t_config *config = iniciar_config("cpu.cfg");

    char *nombre_cpu = string_from_format("CPU %i", identificador);

    { // Iniciar el logger con un nombre que contenga al identificador.

        crear_directorio("log");
        char *log_filename = string_from_format("log/cpu%u.log", identificador);
        char *log_level = config_get_string_value(config, "LOG_LEVEL");
        iniciar_logger(log_filename, nombre_cpu, log_level);

        free(log_filename);
    }
    log_debug(logger, "Módulo %s iniciado", nombre_cpu);

    t_socket socket_cliente_kernel;
    { // Conexión a Kernel
        char* ip_kernel = config_get_string_value(config, "IP_KERNEL");
        char* puerto_kernel = config_get_string_value(config, "PUERTO_KERNEL_DISPATCH");
        socket_cliente_kernel = crear_socket_cliente(ip_kernel, puerto_kernel);
    }
    enviar_identificador(socket_cliente_kernel, identificador);

    t_socket socket_cliente_memoria;
    { // Conexión a Memoria
        char* ip_memoria = config_get_string_value(config, "IP_MEMORIA");
        char* puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA");
        socket_cliente_memoria = crear_socket_cliente(ip_memoria, puerto_memoria);
    }

    {
        char *handshake = string_from_format("HOLA SOY CPU %i", identificador);
        enviar_string(socket_cliente_memoria, handshake);
        free(handshake);
    }

    // Cerrar conexiones
    close(socket_cliente_kernel);
    close(socket_cliente_memoria);

    log_debug(logger, "Módulo %s finalizado", nombre_cpu);
    log_destroy(logger);
    config_destroy(config);
    return 0;
}
