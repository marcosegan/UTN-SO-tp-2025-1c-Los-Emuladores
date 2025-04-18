#include <utils/hello.h>

//Se crea el socket de servidor y se realizan las funciones socket(), bind() y listen()
t_socket crear_socket_servidor(char* puerto) {
    struct addrinfo hints = {
        .ai_family = AF_INET,
        .ai_socktype = SOCK_STREAM,
        .ai_flags = AI_PASSIVE
    }, *server_info;

    int error = getaddrinfo(NULL, puerto, &hints, &server_info);

    if(error != 0){
        log_error(
            logger, "ERROR getaddrinfo en servidor: %s [puerto=%s]",
            strerror(errno), puerto
        );
        abort();
    }

    t_socket fd_escucha = socket(
        server_info->ai_family,
        server_info->ai_socktype,
        server_info->ai_protocol
    );

    if (fd_escucha == -1){
        log_error(
            logger, "ERROR socket en servidor: %s [puerto=%s]",
            strerror(errno), puerto
        );
        abort();
    }

    error = setsockopt(fd_escucha, SOL_SOCKET, SO_REUSEPORT, &(int){1}, sizeof(int));

    error = bind(fd_escucha, server_info->ai_addr, server_info->ai_addrlen);
    if(error != 0){
        log_error(
            logger, "ERROR bind en servidor: %s [puerto=%s]",
            strerror(errno), puerto
        );
        abort();
    }

    error = listen(fd_escucha, SOMAXCONN);
    if(error != 0){
        log_error(
            logger, "ERROR listen en servidor: %s [puerto=%s]",
            strerror(errno), puerto
        );
        abort();
    }

    freeaddrinfo(server_info);
    return fd_escucha;
}

//Se crea el socket de conexión, se realiza la función accept()
t_socket aceptar_cliente(t_socket fd_escucha) {
    t_socket fd_conexion = accept(fd_escucha, NULL, NULL);
    if (fd_conexion == -1){
        log_error(logger, "ERROR al aceptar cliente: %s", strerror(errno));
        abort();
    }
    return fd_conexion;
}

//Se crea el socket de cliente, se realizan las funciones socket() y connect()
t_socket crear_socket_cliente(const char *ip, const char *puerto) {
    struct addrinfo hints = {
        .ai_family = AF_INET,
        .ai_socktype = SOCK_STREAM
    }
    , *server_info;

    int error = getaddrinfo(ip, puerto, &hints, &server_info);
    if (error != 0) {
        log_error(
            logger, "ERROR getaddrinfo en cliente: %s [ip=%s puerto=%s]",
            strerror(errno), ip, puerto
        );
        abort();
    }

    t_socket fd_conexion = socket(
            server_info->ai_family,
            server_info->ai_socktype,
            server_info->ai_protocol
        );
    if (fd_conexion == -1) {
        log_error(
            logger, "ERROR socket en cliente: %s [ip=%s puerto=%s]",
            strerror(errno), ip, puerto
        );
        abort();
    }

    /* Esperar a que el servidor inicie para conectarse.
     *
     * O más precisamente, intentar conectarse a la dirección reiteradamente
     * hasta que esta tenga un servidor escuchando.
     */
    while (true) {

        error = connect(fd_conexion, server_info->ai_addr, server_info->ai_addrlen);

        if (error != 0) {
            if (errno == ECONNREFUSED) {
                // Nadie está escuchando en este puerto. Reintentar
                log_debug(
                    logger, "ERROR en cliente: ¿El server no está en listen? Reintentando [ip=%s puerto=%s]",
                    ip, puerto
                );

                /* Esperar antes de reintentar.
                 *
                 * Esta línea podría quitarse sin problemas pero no quiero que
                 * reintente miles de veces por segundo (o más) y se llene la
                 * consola de logs.
                 *
                 * Sin esto, el archivo .log también alcanzaría cien mil líneas
                 * del mismo error en cuestión de segundos (sin exagerar).
                 */
                sleep(1);

                continue;
            }

            log_error(
                logger, "ERROR connect en cliente: %s [ip=%s puerto=%s]",
                strerror(errno), ip, puerto
            );
            abort();
        }
        freeaddrinfo(server_info);
        return fd_conexion;
    }
}

//Funciones para enviar y recibir mensajes entre modulos, utilizando serialización:

void enviar_bytes(t_socket socket_conexion, const void *bytes, t_longitud_mensaje cantidad_bytes) {
    ssize_t bytes_enviados = send(socket_conexion, bytes, cantidad_bytes, 0);
    if (bytes_enviados == -1) {
        log_error(logger, "Error al enviar datos: %s", strerror(errno));
    }
}

void enviar_string(t_socket socket_conexion, char *mensaje) {
    const t_longitud_mensaje longitud = string_length(mensaje);


    const t_longitud_mensaje longitud_datos = sizeof(t_longitud_mensaje)+longitud;
    uint8_t *datos = malloc(longitud_datos);
    if (datos == NULL) {
        log_error(logger, "Error malloc: %s\n", strerror(errno));
        abort();
    }

    {
        uint8_t *datos_ptr = datos;
        memcpy(datos_ptr, &longitud, sizeof(longitud));
        datos_ptr += sizeof(longitud);

        memcpy(datos_ptr, mensaje, longitud);
        datos_ptr += longitud;

        enviar_bytes(socket_conexion, datos, longitud_datos);
    }
    free(datos);
}

void recibir_bytes(t_socket socket_conexion, void *bytes, t_longitud_mensaje cantidad_bytes) {
    ssize_t bytes_recibidos = recv(socket_conexion, bytes, cantidad_bytes, 0);
    if (bytes_recibidos == -1) {
        log_error(logger, "Error al recibir datos: %s", strerror(errno));
    }
}

char *recibir_string(t_socket socket_conexion) {

    t_longitud_mensaje cantidad_bytes;
    recibir_bytes(socket_conexion, &cantidad_bytes, sizeof(cantidad_bytes));

    // Dejo un caracter extra para el '\0'
    char *string = malloc(cantidad_bytes+1);
    if (string == NULL) {
        log_error(logger, "Error malloc: %s [size=%u]", strerror(errno), cantidad_bytes);
    }

    //sleep(1);

    recibir_bytes(socket_conexion, string, cantidad_bytes);
    string[cantidad_bytes] = '\0';

    return string;
}

void saludo_como_servidor(t_socket fd_conexion, char *respuesta) {

    char *mensaje = recibir_string(fd_conexion);
    puts(mensaje);
    free(mensaje);
    enviar_string(fd_conexion, respuesta);
}
void saludo_como_cliente(t_socket fd_conexion, char *mensaje_inicial) {

    enviar_string(fd_conexion, mensaje_inicial);
    char *mensaje = recibir_string(fd_conexion);
    puts(mensaje);
    free(mensaje);
}
