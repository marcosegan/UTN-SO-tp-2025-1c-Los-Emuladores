#include <utils/hello.h>
#include <utils/hilos.h>
#include <utils/wrappers.h>
#include <ctype.h>

//t_config* config = NULL; (Para comunicacion Kernel - Memoria)

//Se verifica que el String es un numero natural recorriendolo todo y verificando que este solo compuesto de numeros:
bool stringEsNumeroNatural(const char *str) {
    while(isdigit(*str)) {
        ++str;
    }
    if (*str != '\0')
        return false;
    return true;
}

//Esta función recibe el ID de la CPU que se conecta al Kernel, lo guarda  y lo muestra por log:
void comunicacion_cpu(t_socket socket_cpu)
{
    unsigned identificador = -1;

    char *orden = recibir_string(socket_cpu);

    char *token = strtok(orden, " ");

    if (!strcmp(token, "ID")) {

        token = strtok(NULL, " \n");
        if (stringEsNumeroNatural(token)) {
            identificador = atoi(token);
        }

        log_debug(logger, "El identificador de la CPU es %d", identificador);

    }

}

//Se ejecuta un hilo para atender a una CPU:
void *hilo_atender_cpu (void *arg) {
    HiloDeRespuesta *hilo = arg;

    comunicacion_cpu(hilo->cliente);
    close(hilo->cliente);
    return NULL;
}

int main(int argc, char* argv[]) {

    t_config *config;

    config = iniciar_config("kernel.cfg");
    //config = config; (Para comunicacion Kernel - Memoria)

    iniciar_logger("kernel.log","KERNEL", config_get_string_value(config, "LOG_LEVEL"));

    log_debug(logger, "Módulo Kernel iniciado");

    char* puerto_cpu = config_get_string_value(config, "PUERTO_ESCUCHA_DISPATCH"); //CPU
    /*
    char* puerto_io = config_get_string_value(config, "PUERTO_ESCUCHA_IO"); //IO
    char* ip_memoria = config_get_string_value(config, "IP_MEMORIA"); //MEMORIA
    char* puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA"); //MEMORIA
    //*/

    //Kernel como servidor del CPU e IO
    //t_socket socket_servidor_io = crear_socket_servidor(puerto_io);

    ServidorMultihilo servidor_cpu = {
        .socket = crear_socket_servidor(puerto_cpu),
        .funcion_handler = hilo_atender_cpu,
    };
    crear_servidor_multihilo(&servidor_cpu);

    int error;
    error = pthread_join(servidor_cpu.hilo_principal, NULL);

    //t_socket socket_conexion_io = aceptar_cliente(socket_servidor_io);

    //Kernel como cliente de la Memoria
    //t_socket socket_cliente_memoria = crear_socket_cliente(ip_memoria, puerto_memoria);

    //Mensajes

    /*
    saludo_como_servidor(socket_conexion_io, "Copiado IO, soy el Kernel");

    saludo_como_cliente(socket_cliente_memoria, "Hola Memoria, soy el Kernel");
    //*/

    // Cerrar conexiones
    /*
    close(socket_servidor_io);

    close(socket_conexion_cpu);
    close(socket_conexion_io);

    close(socket_cliente_memoria);
    //*/

    log_debug(logger, "Modulo Kernel finalizado");
    log_destroy(logger);
    config_destroy(config);
    return 0;
}
