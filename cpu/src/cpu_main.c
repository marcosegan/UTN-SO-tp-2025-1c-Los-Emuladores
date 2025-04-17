#include <utils/hello.h>

int main(int argc, char* argv[]) {
    saludar("cpu");

    iniciar_logger("cpu.log", "CPU");
    t_config *config = iniciar_config("cpu.cfg");

    t_socket socket_cliente = crear_socket_cliente("127.0.0.1", "4444");
    enviar_string(socket_cliente, "Hola pepe, aguante boca!\n");

    log_destroy(logger);
    config_destroy(config);
    return 0;
}
