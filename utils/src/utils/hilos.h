#ifndef UTILS_HILOS_H_
#define UTILS_HILOS_H_

#include "hello.h"

typedef struct {
    pthread_t hilo_principal;
    t_socket socket;
    void *(*funcion_handler)(void*);
} ServidorMultihilo;

typedef struct {
    pthread_t descriptor;
    t_socket cliente;
    size_t reserva_datos; // ??
    void *datos; // ??
    //uint8_t datos[];
} HiloDeRespuesta;

/*
 * Crea e inicia un hilo de escucha llamando a pthread_create()
 */
void crear_servidor_multihilo(ServidorMultihilo *hilo);


#endif
