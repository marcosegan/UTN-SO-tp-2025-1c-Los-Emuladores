#include <utils/hello.h>

int main(int argc, char* argv[]) {
    saludar("memoria");

    iniciar_logger("memoria.log","MEMORIA");
    t_config *config = iniciar_config("memoria.cfg");
    char* puerto_escucha = config_get_string_value(config, "PUERTO_ESCUCHA");

    t_socket socket_servidor_cpu = crear_socket_servidor(puerto_escucha);
    t_socket socket_conexion_cpu = aceptar_cliente(socket_servidor_cpu);
    t_socket socket_servidor_kernel = crear_socket_servidor(puerto_escucha);
    t_socket socket_conexion_kernel = aceptar_cliente(socket_servidor_kernel);

    saludo_como_servidor(socket_conexion_kernel, "Copiado Kernel, soy la Memoria");


    log_destroy(logger);
    config_destroy(config);
    return 0;
}
