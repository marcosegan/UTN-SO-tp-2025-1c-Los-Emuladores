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
    char buffer[256];
    while (1) {

        // Usar la función recibir_string() de utils/sockets.h para reducir estas 6 lineas a una o dos.

        int bytes = recv(socket, buffer, sizeof(buffer) - 1, 0);
        if (bytes <= 0) {
            log_info(logger, "Conexión cerrada por Kernel o error en recepción");
            break;
        }
        buffer[bytes] = '\0';


        log_info(logger, "Mensaje recibido del Kernel: %s", buffer);

        if (strcmp(buffer, "FIN") == 0) {
            log_info(logger, "Kernel solicitó cerrar la conexión");
            break;
        }

        // Procesar mensaje: separar dispositivo y tiempo
        char* dispositivo = strtok(buffer, ":");
        char* tiempo_str = strtok(NULL, ":");

        if (dispositivo == NULL || tiempo_str == NULL) {
            log_error(logger, "Mensaje inválido: %s", buffer);
            continue;  // Ignorar y seguir escuchando
        }

        int tiempo = atoi(tiempo_str);
        log_info(logger, "Procesando I/O para dispositivo %s con tiempo %d ms", dispositivo, tiempo);

        // Simular la operación I/O con sleep
        usleep(tiempo * 1000);

        // Enviar respuesta de finalización
        char respuesta[64];
        snprintf(respuesta, sizeof(respuesta), "FIN_IO:%s", dispositivo);
        send(socket, respuesta, strlen(respuesta), 0);

        log_info(logger, "Finalizada operación I/O para dispositivo %s", dispositivo);
    }
}

int main(int argc, char* argv[]) {
    saludar("io");

    if (argc < 2) {
        printf("Uso: %s <NOMBRE_DISPOSITIVO>\n", argv[0]);
        return EXIT_FAILURE;
    }

    config = iniciar_config("io.cfg");
    iniciar_logger("io.log", "IO", config_get_string_value(config, "LOG_LEVEL"));

    const char* ip_kernel = config_get_string_value(config, "IP_KERNEL");
    const char* puerto_kernel = config_get_string_value(config, "PUERTO_KERNEL");

    log_info(logger, "Conectando a Kernel en %s:%s", ip_kernel, puerto_kernel);

    //Conexión a Kernel
    t_socket socket_cliente = crear_socket_cliente(ip_kernel, puerto_kernel);
    saludo_como_cliente(socket_cliente, "Hola Kernel, soy el modulo IO");

    manejar_mensaje(socket_cliente);

    // Cerrar conexión
    close(socket_cliente);

    log_destroy(logger);
    config_destroy(config);
    return 0;
}
