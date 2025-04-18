//Orden de ejecución:
// 1) Memoria
// 2) Kernel
// 3) CPU
// 4) IO
#include <utils/hello.h>

int main(int argc, char* argv[]) {
    saludar("memoria");

    iniciar_logger("memoria.log","MEMORIA");
    t_config *config = iniciar_config("memoria.cfg");
    char* puerto_escucha = config_get_string_value(config, "PUERTO_ESCUCHA");
    t_socket socket_servidor = crear_socket_servidor(puerto_escucha);
    
    //Actua como servidor de Kernel
    t_socket socket_conexion_kernel = aceptar_cliente(socket_servidor);
    saludo_como_servidor(socket_conexion_kernel, "Copiado Kernel, soy la Memoria");
    
    //Actua como servidor del CPU
    t_socket socket_conexion_cpu = aceptar_cliente(socket_servidor);
    saludo_como_servidor(socket_conexion_cpu, "Copiado CPU, soy la Memoria");
    
    log_destroy(logger);
    config_destroy(config);
    return 0;
}
