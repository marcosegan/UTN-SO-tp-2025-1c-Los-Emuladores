#include <utils/hello.h>

int main(int argc, char* argv[]) {
    saludar("cpu");

    iniciar_logger("cpu.log","CPU");
    t_config *config = iniciar_config("cpu.cfg");
    
    t_socket socket_cliente = crear_socket_cliente("127.0.0.1","4444");
    
    const char *mensaje = "Hola pepe, aguante boca!";
    ssize_t bytes_enviados = send(socket_cliente, mensaje, strlen(mensaje), 0);

    log_destroy(logger);
    config_destroy(config);
    return 0;
}