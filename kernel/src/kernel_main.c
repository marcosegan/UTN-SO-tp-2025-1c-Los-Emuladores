#include <utils/hello.h>

#include <ctype.h>

bool stringEsNumeroNatural(const char *str) {
    while(isdigit(*str)) {
        ++str;
    }
    if (*str != '\0')
        return false;
    return true;
}

void comunicacion_cpu(t_socket socket_cpu)
{
    //saludo_como_servidor(socket_cpu, "Copiado CPU, soy el Kernel");

    unsigned identificador = -1;

    char *orden = recibir_string(socket_cpu);

    char *token = strtok(orden, " ");

    if (!memcmp(token, "ID", 3)) {

        token = strtok(NULL, " \n");
        if (stringEsNumeroNatural(token)) {
            identificador = atoi(token);
        }

        log_trace(logger, "El identificador de la CPU es %d", identificador);

    }

}

int main(int argc, char* argv[]) {
    saludar("kernel");

    t_config *config = iniciar_config("kernel.cfg");
    iniciar_logger("kernel.log","KERNEL", config_get_string_value(config, "LOG_LEVEL"));

    char* puerto_cpu = config_get_string_value(config, "PUERTO_ESCUCHA_DISPATCH"); //CPU
    /*
    char* puerto_io = config_get_string_value(config, "PUERTO_ESCUCHA_IO"); //IO
    char* ip_memoria = config_get_string_value(config, "IP_MEMORIA"); //MEMORIA
    char* puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA"); //MEMORIA
    //*/

    //Kernel como servidor del CPU e IO
    t_socket socket_servidor_cpu = crear_socket_servidor(puerto_cpu);
    //t_socket socket_servidor_io = crear_socket_servidor(puerto_io);

    t_socket socket_conexion_cpu = aceptar_cliente(socket_servidor_cpu);
    //t_socket socket_conexion_io = aceptar_cliente(socket_servidor_io);

    //Kernel como cliente de la Memoria
    //t_socket socket_cliente_memoria = crear_socket_cliente(ip_memoria, puerto_memoria);

    //Mensajes

    comunicacion_cpu(socket_conexion_cpu);

    /*
    saludo_como_servidor(socket_conexion_io, "Copiado IO, soy el Kernel");

    saludo_como_cliente(socket_cliente_memoria, "Hola Memoria, soy el Kernel");
    //*/

    // Cerrar conexiones
    close(socket_servidor_cpu);
    /*
    close(socket_servidor_io);

    close(socket_conexion_cpu);
    close(socket_conexion_io);

    close(socket_cliente_memoria);
    //*/

    log_destroy(logger);
    config_destroy(config);
    return 0;
}
