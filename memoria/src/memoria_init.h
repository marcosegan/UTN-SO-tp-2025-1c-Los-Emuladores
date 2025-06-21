#ifndef MEMORIA_INIT_H_
#define MEMORIA_INIT_H_

#include <utils/hello.h>
#include "pseudocodigo.h"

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

    ArrayProgramas programas;
    pthread_mutex_t mutex;
} Memoria;

// MEMORIA Y MARCOS
void memoria_inicializar(Memoria *estado);
void memoria_destruir(Memoria *estado);

//NUEVO de kernel responder si hay espacio
void memoria_iniciar_servidor(const char* puerto_escucha);

#endif
