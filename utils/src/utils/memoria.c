#include "memoria.h"

// Funcion para obtener todos los datos del config
t_memoria_config* memoria_leer_config(void) {
    t_config* config = iniciar_config("memoria.cfg");
    if(config == NULL) {
        printf("ERROR: No se pudo abrir memoria.cfg\n");
        exit(EXIT_FAILURE);
    }

    t_memoria_config* mem_config = malloc(sizeof(t_memoria_config));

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
    return mem_config;
}

//liberamos la memoria reservada para leer el config
void memoria_liberar_config(t_memoria_config* config) {
    free(config->path_swapfile);
    free(config->log_level);
    free(config->dump_path);
    free(config);
}

//logger de memoriainiciado
void memoria_iniciar_logger(char* log_level) {
    if (logger != NULL) return; //logger ya iniciado

    iniciar_logger("memoria.log", "MEMORIA", log_level);
}

//devuelve puntero a el logger de memoria (logger valiable global en hello.h)
// ¿Por qué no usar logger directamente si es global?
t_log* memoria_logger_get(void) {
    return logger;
}

//estructura de memoria mock (para ckeckpoit 2 sin tablas)
void memoria_inicializar(EstadoMemoria *estado, t_memoria_config* config) {

    estado->memoria_real = NULL;
    estado->marcos_ocupados = NULL;
    estado->cantidad_marcos = 0;
    estado->config_global = NULL;

    if(config == NULL) {
        log_error(logger, "ERROR: Config nula en memoria_inicializar\n");
        exit(EXIT_FAILURE);
    }

    estado->config_global = config;

    //obtengo del config los datos para determinar la cantidad de marcos
    estado->cantidad_marcos = config->tam_memoria / config->tam_pagina;

    //asigno espacio para la memoria con los datos del config
    estado->memoria_real = malloc(config->tam_memoria);
    if(estado->memoria_real == NULL) {
        log_error(logger, "malloc memoria_real");
        exit(EXIT_FAILURE);
    }
    memset(estado->memoria_real, 0, config->tam_memoria);

    //hago un bool por cada marco para determinar si se encuentran ocupados o no
    estado->marcos_ocupados = malloc(sizeof(bool) * estado->cantidad_marcos);
    if(estado->marcos_ocupados == NULL) {
        log_error(logger, "malloc marcos_ocupados");
        free(estado->memoria_real);
        exit(EXIT_FAILURE);
    }
    //para el mock los marco a todos como libres, luego hay que cambiarlo para el ultimo ckeckpoint
    for(int i = 0; i < estado->cantidad_marcos; i++) {
        estado->marcos_ocupados[i] = false;
    }
}

//libero memoria
void memoria_destruir(EstadoMemoria *estado) {
    free(estado->memoria_real);
    free(estado->marcos_ocupados);

    estado->memoria_real = NULL;
    estado->marcos_ocupados = NULL;
    estado->config_global = NULL;
    estado->cantidad_marcos = 0;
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

    while (1) {
        uint32_t opcode;
        ssize_t recibido = recv(socket_kernel, &opcode, sizeof(opcode), 0);

        if (recibido <= 0) {
            log_info(logger, "Kernel desconectado o error en recv\n");
            break;
        }

        if (opcode == OPCODE_HAY_ESPACIO) {
            uint8_t respuesta = 1;  // siempre hay espacio (mock) por ahora
            send(socket_kernel, &respuesta, sizeof(respuesta), 0);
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
