#include <utils/hello.h>

unsigned obtener_identificador(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s [identificador]\n", *argv);
        exit(1);
    }
    return atoi(argv[1]);
}

int main(int argc, char* argv[]) {

    unsigned identificador = obtener_identificador(argc, argv);

    t_config *config = iniciar_config("cpu.cfg");

    { // Iniciar el logger con un nombre que contenga al identificador.

        crear_directorio("log");

        char *log_filename = string_from_format("log/cpu%u.log", identificador);

        iniciar_logger(log_filename, "CPU", config_get_string_value(config, "LOG_LEVEL"));

        free(log_filename);
    }

    //Conexión a Kernel
    char* ip_kernel = config_get_string_value(config, "IP_KERNEL");
    char* puerto_kernel = config_get_string_value(config, "PUERTO_KERNEL_DISPATCH");
    t_socket socket_cliente_kernel = crear_socket_cliente(ip_kernel, puerto_kernel);

    // TODO: Función para enviar órdenes?
    {
        char *orden = string_from_format("ID %u\n", identificador);
        enviar_string(socket_cliente_kernel, orden);
        free(orden);
    }


    //Conexión a Memoria
    /*
    char* ip_memoria = config_get_string_value(config, "IP_MEMORIA");
    char* puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA");
    t_socket socket_cliente_memoria = crear_socket_cliente(ip_memoria, puerto_memoria);
    saludo_como_cliente(socket_cliente_memoria, "Hola Memoria, soy la CPU\n");
    //*/

    // Cerrar conexiones
    close(socket_cliente_kernel);
    //close(socket_cliente_memoria);

    log_destroy(logger);
    config_destroy(config);
    return 0;
}
