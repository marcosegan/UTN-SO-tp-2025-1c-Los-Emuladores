#include "memoria.h"

static char* memoria_real = NULL;
static bool* marcos_ocupados = NULL;
static int cantidad_marcos = 0;
static t_memoria_config* config_global = NULL;

t_memoria_config* memoria_leer_config(void) {
    // Usa tu función para levantar config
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
t_log* memoria_logger_get(void) {
    return logger;

//estructura de memoria mock (para ckeckpoit 2 sin tablas)
void memoria_inicializar(t_memoria_config* config) {
    if(config == NULL) {
        printf("ERROR: Config nula en memoria_inicializar\n");
        exit(EXIT_FAILURE);
    }

    config_global = config;

    //obtengo del config los datos para determinar la cantidad de marcos 
    cantidad_marcos = config->tam_memoria / config->tam_pagina;

    //asigno espacio para la memoria con los datos del config
    memoria_real = malloc(config->tam_memoria);
    if(memoria_real == NULL) {
        perror("malloc memoria_real");
        exit(EXIT_FAILURE);
    }
    memset(memoria_real, 0, config->tam_memoria);

    //hago un bool por cada marco para determinar si se encuentran ocupados o no
    marcos_ocupados = malloc(sizeof(bool) * cantidad_marcos);
    if(marcos_ocupados == NULL) {
        perror("malloc marcos_ocupados");
        free(memoria_real);
        exit(EXIT_FAILURE);
    }
    //para el mock los marco a todos como libres, luego hay que cambiarlo para el ultimo ckeckpoint
    for(int i = 0; i < cantidad_marcos; i++) {
        marcos_ocupados[i] = false;
    }
}

//libero memoria
void memoria_destruir(void) {
    if(memoria_real != NULL) {
        free(memoria_real);
        memoria_real = NULL;
    }
    if(marcos_ocupados != NULL) {
        free(marcos_ocupados);
        marcos_ocupados = NULL;
    }
    config_global = NULL;
    cantidad_marcos = 0;
}

//para el mock siempre respondo que hay memoria disponible
bool hay_espacio_en_memoria(void) {
    return true; // Siempre decimos que hay espacio libre
}
}
