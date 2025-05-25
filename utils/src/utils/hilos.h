#ifndef UTILS_HILOS_H_
#define UTILS_HILOS_H_

#include "hello.h"

typedef struct {
    /*
     * Hilo que se crea llamando a crear_servidor_multihilo(). Se encarga de
     * gestionar los clientes, creando una estructura de tipo HiloDeRespuesta y
     * llamando a funcion_handler cada vez que se recibe una nueva conexión.
     */
    pthread_t hilo_principal;

    /*
     * Socket del servidor. Puede crearse con crear_socket_servidor().
     */
    t_socket socket;

    /*
     * Puntero a una función encargada de manejar toda la transferencia de datos
     * con el cliente desde el momento en que se acepta la conexión.
     *
     * Toma como argumento un HiloDeRespuesta*, estructura que contiene el
     * socket del cliente, entre otras cosas.
     */
    void *(*funcion_handler)(void*);
} ServidorMultihilo;

typedef struct {
    /*
     * Hilo encargado de atender la conexión de un único cliente.
     */
    pthread_t descriptor;

    /*
     * Socket del cliente cuya conexión fue aceptada por el servidor multihilo.
     */
    t_socket cliente;

    size_t reserva_datos; // En desuso
    void *datos; // En desuso
    //uint8_t datos[];
} HiloDeRespuesta;

/*
 * Crea e inicia un hilo de escucha usando la librería pthread, para poder
 * atender múltiples clientes al mismo tiempo en un mismo puerto.
 *
 * hilo->socket e hilo->funcion_handler deben estar definidos antes de la
 * llamada (mirar la declaración de ServidorMultihilo para más detalles).
 *
 * Se debe llamar a pthread_join antes de finalizar el programa, para que los
 * hilos completen su trabajo.
 */
void crear_servidor_multihilo(ServidorMultihilo *hilo);


#endif
