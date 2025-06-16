#include "memoria_init.h"

// Funcion para obtener todos los datos del config
static void memoria_leer_config(t_memoria_config *mem_config) {
    t_config* config = iniciar_config("memoria.cfg");
    if(config == NULL) {
        // En este punto el logger no está inicializado, por eso no uso log_error
        fprintf(stderr, "ERROR: No se pudo abrir memoria.cfg\n");
        exit(EXIT_FAILURE);
    }

    mem_config->puerto_escucha = config_get_int_value(config, "PUERTO_ESCUCHA");
    mem_config->tam_memoria = config_get_int_value(config, "TAM_MEMORIA");
    mem_config->tam_pagina = config_get_int_value(config, "TAM_PAGINA");
    mem_config->entradas_por_tabla = config_get_int_value(config, "ENTRADAS_POR_TABLA");
    mem_config->cantidad_niveles = config_get_int_value(config, "CANTIDAD_NIVELES");
    mem_config->retardo_memoria = config_get_int_value(config, "RETARDO_MEMORIA");
    mem_config->path_swapfile = strdup(config_get_string_value(config, "PATH_SWAPFILE"));
    mem_config->retardo_swap = config_get_int_value(config, "RETARDO_SWAP");
    mem_config->log_level = strdup(config_get_string_value(config, "LOG_LEVEL"));
    mem_config->dump_path = strdup(config_get_string_value(config, "DUMP_PATH"));

    config_destroy(config);
}

//liberamos la memoria reservada para leer el config
static void memoria_liberar_config(t_memoria_config* config) {
    free(config->path_swapfile);
    free(config->log_level);
    free(config->dump_path);

    config->path_swapfile = NULL;
    config->log_level = NULL;
    config->dump_path = NULL;
}

// estructura de memoria mock (para ckeckpoit 2 sin tablas)
void memoria_inicializar(EstadoMemoria *mem) {

    mem->memoria_real = NULL;
    mem->marcos_ocupados = NULL;
    mem->cantidad_marcos = 0;

    memoria_leer_config(&mem->config);
    if (config == NULL) {
        fprintf(stderr, "ERROR: Config nula en memoria_inicializar\n");
        exit(EXIT_FAILURE);
    }

    assert(logger == NULL);
    iniciar_logger("memoria.log", "MEMORIA", mem->config.log_level);
    log_info(logger, "Iniciando módulo Memoria en puerto %d", mem->config.puerto_escucha);

    //obtengo del config los datos para determinar la cantidad de marcos
    mem->cantidad_marcos = mem->config.tam_memoria / mem->config.tam_pagina;

    //asigno espacio para la memoria con los datos del config
    mem->memoria_real = calloc_o_abort(1, mem->config.tam_memoria);

    //hago un bool por cada marco para determinar si se encuentran ocupados o no
    mem->marcos_ocupados = malloc_o_abort(sizeof(bool) * mem->cantidad_marcos);

    //para el mock los marco a todos como libres, luego hay que cambiarlo para el ultimo ckeckpoint
    for(int i = 0; i < mem->cantidad_marcos; i++) {
        mem->marcos_ocupados[i] = false;
    }
}

//libero memoria
void memoria_destruir(EstadoMemoria *mem) {
    free(mem->memoria_real);
    free(mem->marcos_ocupados);

    mem->memoria_real = NULL;
    mem->marcos_ocupados = NULL;
    mem->cantidad_marcos = 0;

    memoria_liberar_config(&mem->config);
    log_destroy(logger);
}

//NUEVO para kernel y manejo de consulta si hay espacio
void memoria_iniciar_servidor(const char* puerto_escucha) {
    t_socket socket_servidor = crear_socket_servidor(puerto_escucha);
    if (socket_servidor == -1) {
        log_error(logger, "Error creando socket servidor");
        exit(EXIT_FAILURE);
    }

    log_info(logger, "ERROR: Config nula en memoria_inicializar\n");
    t_socket socket_kernel = aceptar_cliente(socket_servidor);
    saludo_como_servidor(socket_kernel, "Copiado Kernel, soy la Memoria");

    while (true) {
        uint32_t opcode;

        ssize_t recibido = recibir_bytes(socket_kernel, &opcode, sizeof(opcode));
        if (recibido == 0) {
            log_info(logger, "Kernel desconectado");
            break;
        }

        if (opcode == OPCODE_HAY_ESPACIO) {
            uint8_t respuesta = 1;  // siempre hay espacio (mock) por ahora
            enviar_bytes(socket_kernel, &respuesta, sizeof(respuesta));
            log_info(logger,"Respondí al Kernel con: %d\n", respuesta);
        } else {
            log_info(logger,"Opcode desconocido recibido: %d\n", opcode);
        }
    }

    close(socket_kernel);
    close(socket_servidor);

}
//para el mock siempre respondo que hay memoria disponible
bool hay_espacio_en_memoria(void) {
    return true; // Siempre decimos que hay espacio libre
}
