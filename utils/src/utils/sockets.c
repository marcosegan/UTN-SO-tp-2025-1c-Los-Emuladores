#include <utils/hello.h>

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

t_socket aceptar_cliente(t_socket fd_escucha) {
    t_socket fd_conexion = accept(fd_escucha, NULL, NULL);
    if (fd_conexion == -1){
        log_error(logger, "ERROR al aceptar cliente: %s", strerror(errno));
        abort();
    }
    return fd_conexion;
}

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

    error = connect(fd_conexion, server_info->ai_addr, server_info->ai_addrlen);
    if (error != 0) {
        log_error(
            logger, "ERROR connect en cliente: %s [ip=%s puerto=%s]",
            strerror(errno), ip, puerto
        );
        abort();
    }

    freeaddrinfo(server_info);
    return fd_conexion;
}

void enviar_string(t_socket socket_conexion, char *mensaje) {
    ssize_t bytes_enviados = send(socket_conexion, mensaje, string_length(mensaje), 0);
    if (bytes_enviados == -1) {
        log_error(logger, "Error al enviar datos: %s", strerror(errno));
    }
}
