#ifndef UTILS_HILOS_H_
#define UTILS_HILOS_H_

#include "base.h"
#include "sockets.h"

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

    /*
     * De uso opcional.
     *
     * Cada hilo que invoca a funcion_handler tiene una copia de este puntero
     * para guardar todas las variables que los hilos necesiten compartir.
     *
     * La idea es que datos_compartidos apunte a un struct que sea utilizado y
     * gestionado por funcion_handler. El struct puede contener los semáforos y
     * mutex que hagan falta
     */
    void *datos_compartidos;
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

    /*
     * ver datos_compartidos en ServidorMultihilo.
     */
    void *datos_compartidos;
} HiloDeRespuesta;

/*
 * Crea e inicia un hilo de escucha usando la librería pthread, para poder
 * atender múltiples clientes al mismo tiempo en un mismo puerto.
 *
 * Cada vez que se recibe una nueva conexión, se crea un nuevo hilo.
 *
 * hilo->socket, hilo->funcion_handler y opcionalmente hilo->datos_compartidos
 * deben estar definidos antes de la llamada (mirar la declaración de
 * ServidorMultihilo para más detalles).
 *
 * Se debe llamar a pthread_join antes de finalizar el programa, para que los
 * hilos completen su trabajo.
 */
void crear_servidor_multihilo(ServidorMultihilo *hilo);


#endif
