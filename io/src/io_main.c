#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <commons/config.h>
#include <commons/log.h>
#include <utils/hello.h>
#include <utils/sockets.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

t_config* config;

void manejar_mensaje(t_socket socket) {
    while (1) {

        char* buffer = recibir_string(socket);
        if (buffer == NULL) {
            log_info(logger, "Conexión cerrada por Kernel o error en recepción");
            break;
        }


        log_info(logger, "Mensaje recibido del Kernel: %s", buffer);

        if (strcmp(buffer, "FIN") == 0) {
            log_info(logger, "Kernel solicitó cerrar la conexión");
            break;
        }

        // procesa mensaje, separando dispositivo y tiempo
        char* dispositivo = strtok(buffer, ":");
        char* tiempo_str = strtok(NULL, ":");

        if (dispositivo == NULL || tiempo_str == NULL) {
            log_error(logger, "Mensaje inválido: %s", buffer);
            free(buffer);
            continue;  // ignora y segue escuchando
        }

        int tiempo = atoi(tiempo_str);
        log_info(logger, "Procesando I/O para dispositivo %s con tiempo %d ms", dispositivo, tiempo);

        // Simula la operación io con sleep
        usleep(tiempo * 1000);

        // envia la respuesta de finalización
        char respuesta[64];
        snprintf(respuesta, sizeof(respuesta), "FIN_IO:%s", dispositivo);
        enviar_string(socket, respuesta);

        log_info(logger, "Finalizada operación I/O para dispositivo %s", dispositivo);
        free(buffer);
    }
}

int main(int argc, char* argv[]) {
    saludar("io");

    if (argc < 2) {
        printf("Uso: %s <NOMBRE_DISPOSITIVO>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char* nombre_dispositivo = argv[1];

    config = iniciar_config("io.cfg");
    iniciar_logger("io.log", "IO", config_get_string_value(config, "LOG_LEVEL"));

    const char* ip_kernel = config_get_string_value(config, "IP_KERNEL");
    const char* puerto_kernel = config_get_string_value(config, "PUERTO_KERNEL");

    log_info(logger, "Conectando a Kernel en %s:%s", ip_kernel, puerto_kernel);

    //Conexión a Kernel
    t_socket socket_cliente = crear_socket_cliente(ip_kernel, puerto_kernel);
    saludo_como_cliente(socket_cliente, "Hola Kernel, soy IO");

    enviar_string(socket_cliente, nombre_dispositivo);
    log_info(logger, "Dispositivo informado al Kernel: %s", nombre_dispositivo);

    manejar_mensaje(socket_cliente);

    // Cerrar conexión
    close(socket_cliente);

    log_destroy(logger);
    config_destroy(config);
    return 0;
}
