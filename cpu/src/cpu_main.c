#include <utils/hello.h>

int main(int argc, char* argv[]) {
    saludar("cpu");

    t_config *config = iniciar_config("cpu.cfg");
    iniciar_logger("cpu.log", "CPU", config_get_string_value(config, "LOG_LEVEL"));
    
    //Conexión a Kernel
    char* ip_kernel = config_get_string_value(config, "IP_KERNEL");
    char* puerto_kernel = config_get_string_value(config, "PUERTO_KERNEL_DISPATCH");
    t_socket socket_cliente_kernel = crear_socket_cliente(ip_kernel, puerto_kernel);
    saludo_como_cliente(socket_cliente_kernel, "Hola Kernel, soy la CPU");


    //Conexión a Memoria
    char* ip_memoria = config_get_string_value(config, "IP_MEMORIA"); 
    char* puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA"); 
    t_socket socket_cliente_memoria = crear_socket_cliente(ip_memoria, puerto_memoria);
    saludo_como_cliente(socket_cliente_memoria, "Hola Memoria, soy la CPU\n");

    // Cerrar conexiones
    close(socket_cliente_kernel);
    close(socket_cliente_memoria);

    log_destroy(logger);
    config_destroy(config);
    return 0;
}
