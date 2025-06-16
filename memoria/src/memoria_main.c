#include <utils/hello.h>
#include <utils/memoria.h>
#include <utils/hilos.h>

void atender_kernel(HiloDeRespuesta *hilo) {
    char *orden = recibir_string(hilo->cliente);

    if (!strcmp(orden, "PSEUDOCODIGO")) {
        char *pseudocodigo = recibir_string(hilo->cliente);
        log_trace(logger, "pseudocodigo: \n%s\n", pseudocodigo);

        //estructurar_pseudocodigo(pseudocodigo);
    }

    free(orden);
}

void atender_cpu(HiloDeRespuesta *hilo, int identificador) {
    //saludo_como_servidor(hilo->cliente, "Copiado CPU, soy la Memoria");
}

void *atender_peticiones(void *arg) {

    HiloDeRespuesta *hilo = arg;

    char *handshake = recibir_string(hilo->cliente);

    //log_trace(logger, "Handshake: %s", handshake);

    static char saludo_esperado[] = "HOLA SOY ";

    if (!string_starts_with(handshake, saludo_esperado)) {
        log_error(logger, "Handshake inválido: '%s'", handshake);
        goto finalizar;
    }
    char *argumento_hs = handshake+(sizeof(saludo_esperado)-1);

    //log_trace(logger, "Argumento Handshake: %s", argumento_hs);

    if (!strcmp(argumento_hs, "KERNEL")) {
        log_info(logger, "Kernel conectado - FD del socket: %d", hilo->cliente);
        atender_kernel(hilo);
    }
    else if (string_starts_with(argumento_hs, "CPU")) {
        argumento_hs += strlen("CPU");
        int identificador = atoi(argumento_hs);
        log_debug(logger, "CPU conectado - Identificador: %d", identificador);
        atender_cpu(hilo, identificador);
    }


finalizar:
    free(handshake);
    return NULL;
}


int main(int argc, char* argv[]) {

    t_memoria_config* config = memoria_leer_config();
    EstadoMemoria estado_memoria;

    memoria_iniciar_logger(config->log_level);
    log_info(logger, "Iniciando módulo Memoria en puerto %d", config->puerto_escucha);

    memoria_inicializar(&estado_memoria, config);

    //NUEVO Comunicarse con KERNEL para verificar si hay espacio
    // CONVERTIR EL PUERTO ENTERO A STRING PARA memoria_iniciar_servidor
    char puerto_escucha_str[16]; // Se necesitan por lo menos 10 dígitos más el signo para
                                 // un int de 32 bits.
    snprintf(puerto_escucha_str, sizeof(puerto_escucha_str), "%d", config->puerto_escucha);


    // Este servidor atiende las peticiones del Kernel y del CPU.
    // Es un solo server porque se está escuchando en un único puerto.
    ServidorMultihilo server;
    server.socket = crear_socket_servidor(puerto_escucha_str);
    server.funcion_handler = atender_peticiones;
    crear_servidor_multihilo(&server);


    // Esperar a que finalicen los hilos. Ellos deberían encargarse de cerrar sus
    // conexiones
    int error;
    error = pthread_join(server.hilo_principal, NULL);

    memoria_liberar_config(config);
    log_destroy(logger);
    memoria_destruir(&estado_memoria);
    return 0;
}
