#ifndef MEMORIA_INIT_H_
#define MEMORIA_INIT_H_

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
    t_memoria_config config;
} EstadoMemoria;

// MEMORIA Y MARCOS
void memoria_inicializar(EstadoMemoria *estado);
void memoria_destruir(EstadoMemoria *estado);

//NUEVO de kernel responder si hay espacio
void memoria_iniciar_servidor(const char* puerto_escucha);

#endif
