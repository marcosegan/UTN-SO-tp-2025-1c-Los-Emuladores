#ifndef MEMORIA_H_
#define MEMORIA_H_

#include <utils/hello.h>

//CONFIG
typedef struct {
    int puerto_escucha;
    int tam_memoria;
    int tam_pagina;
    int entradas_por_tabla;
    int cantidad_niveles;
    int retardo_memoria;
    char* path_swapfile;
    int retardo_swap;
    char* log_level;
    char* dump_path;
} t_memoria_config;

typedef struct {
    char* memoria_real;
    bool* marcos_ocupados;
    int cantidad_marcos;
    t_memoria_config* config_global;
} EstadoMemoria;

//obtengo config de memoria.cfg para leer datos leo
t_memoria_config* memoria_leer_config(void);

void memoria_liberar_config(t_memoria_config* config);

//LOGGER
//inicializo logger y guarda en variable static que pertenece a memoria.c llamada memoria_logger
void memoria_iniciar_logger(char* log_level);
//devuelve la variable statatic memoria_logger
t_log* memoria_logger_get(void);

// MEMORIA Y MARCOS
void memoria_inicializar(EstadoMemoria *estado, t_memoria_config* config);
void memoria_destruir(EstadoMemoria *estado);

//NUEVO de kernel responder si hay espacio
void memoria_iniciar_servidor(const char* puerto_escucha);

#endif
