//Orden de ejecución:
// 1) Memoria
// 2) Kernel
// 3) CPU
// 4) IO
#include <utils/hello.h>

int main(int argc, char* argv[]) {
    saludar("io");

    iniciar_logger("io.log","IO");
    t_config *config = iniciar_config("io.cfg");
    const char* ip_kernel = config_get_string_value(config, "IP_KERNEL");
    const char* puerto_kernel = config_get_string_value(config, "PUERTO_KERNEL");

    //Conexión a Kernel
    t_socket socket_cliente = crear_socket_cliente(ip_kernel, puerto_kernel);
    saludo_como_cliente(socket_cliente, "Hola Kernel, soy el modulo IO");
    
    log_destroy(logger);
    config_destroy(config);
    return 0;
}
