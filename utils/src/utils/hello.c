#include <utils/hello.h>

t_log *logger;

void saludar(char* quien) {
    printf("Hola desde %s!!\n", quien);
}

/*Esta función crea un archivo .log recibiendo como parametro el nombre que recibira dicho archivo y
el nombre del proceso. Esto con el objetivo de poder reutilizar la función en los distintos modulos*/
void iniciar_logger(char* nombre_log, char*nombre_proceso){
    logger = log_create(nombre_log, nombre_proceso, true, LOG_LEVEL_DEBUG);
    if (logger == NULL) {
        perror("Error al crear el logger\n");
        abort();
    }
}

/*Esta función crea un config y se puede reutilizar en los distintos modulos*/
t_config* iniciar_config(char* nombre_config){
	t_config* nuevo_config;

    while (true) {
        nuevo_config = config_create(nombre_config);

        if (nuevo_config == NULL) {

            if (errno != ENOENT) {
                // El error no es porque el archivo no exista, sino que puede ser por otra causa.
                log_error(logger, "ERROR config_create: %s", strerror(errno));
                abort();
            }

            // El error es porque el archivo no existe (No such file or directory)
            // Crear un archivo vacío y reintentar.
            FILE *fd = txt_open_for_append(nombre_config);
            if (fd == NULL) {
                perror(nombre_config);
                abort();
            }
            txt_close_file(fd);
        }
        else return nuevo_config;
    }
}

t_socket crear_socket(const char *ip, const char *puerto)
{
    struct addrinfo hints = {
        .ai_family = AF_INET,
        .ai_socktype = SOCK_STREAM
    }
    , *server_info = NULL;

    int err = getaddrinfo(ip, puerto, &hints, &server_info);

    if (err != 0) {
        log_error(logger, "ERROR getaddrinfo");
        abort();
    }

    t_socket fd_conexion =
        socket(
            server_info->ai_family,
            server_info->ai_socktype,
            server_info->ai_protocol
        );

    return fd_conexion;
}

