#include <utils/hello.h>


int main(int argc, char* argv[]) {
    saludar("kernel");
    t_list *lista = list_create();

    iniciar_logger("kernel.log","KERNEL");
    t_config *config = iniciar_config("kernel.cfg");

    t_socket socket_servidor = crear_socket_servidor("4444");
    t_socket socket_conexion = aceptar_cliente(socket_servidor);

    const size_t tamanio_maximo = 256;
    char mensaje[tamanio_maximo];
    ssize_t bytes_recibidos = recv(socket_conexion, mensaje, tamanio_maximo, 0);
    if (bytes_recibidos == -1) {
        log_error(logger, "Error al recibir datos: %s", strerror(errno));
    }
    printf("%s", mensaje);

    log_destroy(logger);
    config_destroy(config);
    return 0;
}
