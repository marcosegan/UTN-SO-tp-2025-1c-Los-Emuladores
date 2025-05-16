#include <utils/hello.h>
#include <utils/memoria.h>

// Si el main no está presente, el linker falla porque no encuentra el punto de entrada.

int main(int argc, char* argv[]) {

    /*
    t_memoria_config* config = memoria_leer_config();

    memoria_iniciar_logger(config->log_level);

    t_log* logger = memoria_logger_get();

    log_info(logger, "Iniciando módulo Memoria en puerto %d", config->puerto_escucha);

    memoria_inicializar(config);


    //NUEVO Comunicarse con KERNEL para verificar si hay espacio
    // CONVERTIR EL PUERTO ENTERO A STRING PARA memoria_iniciar_servidor
    char puerto_escucha_str[6];
    sprintf(puerto_escucha_str, "%d", config->puerto_escucha);

    memoria_iniciar_servidor(puerto_escucha_str);


    /* char* puerto_escucha = config_get_string_value(config, "PUERTO_ESCUCHA");
    t_socket socket_servidor = crear_socket_servidor(puerto_escucha);

    //Actua como servidor de Kernel
    t_socket socket_conexion_kernel = aceptar_cliente(socket_servidor);
    saludo_como_servidor(socket_conexion_kernel, "Copiado Kernel, soy la Memoria");

    //Actua como servidor del CPU
    t_socket socket_conexion_cpu = aceptar_cliente(socket_servidor);
    saludo_como_servidor(socket_conexion_cpu, "Copiado CPU, soy la Memoria");

    // Cerrar conexiones
    close(socket_servidor);
    close(socket_conexion_kernel);
    close(socket_conexion_cpu);

    memoria_liberar_config(config);
    log_destroy(logger);
    memoria_destruir();

    //*/

    return 0;
}
