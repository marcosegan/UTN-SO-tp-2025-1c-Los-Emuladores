#include "hilos.h"
#include "base.h"

/*
 * Los hilos que se crean acá nunca se liberan :(
 *
 * hilo_debe_funcionar queda siempre en true :(
 */
static void *hilo_atender_conexiones(void *argumento) {

    const ServidorMultihilo *servidor = argumento;

    size_t reserva_hilos = 1;
    size_t cantidad_hilos = 0;

    // Array de punteros para solucionar un tema con los hilos y el realloc.
    // Se podría haber usado en su lugar la lista enlazada provista por commons,
    // pero qué se yo...
    HiloDeRespuesta **hilos = malloc_o_abort(reserva_hilos*sizeof(HiloDeRespuesta*));

    const bool hilo_debe_funcionar = true;
    while(hilo_debe_funcionar) {

        if (cantidad_hilos >= reserva_hilos) {
            reserva_hilos *= 2;
            hilos = realloc_o_abort(hilos, reserva_hilos*sizeof(HiloDeRespuesta*));
        }

        // Esta dirección de memoria quedará fija en toda la duración del hilo.
        // Esto evita ciertos bugs.
        hilos[cantidad_hilos] = malloc_o_abort(sizeof(HiloDeRespuesta));
        *hilos[cantidad_hilos] = (HiloDeRespuesta){};
        hilos[cantidad_hilos]->cliente = aceptar_cliente(servidor->socket);
        hilos[cantidad_hilos]->datos_compartidos = servidor->datos_compartidos;

        pthread_create(
            &hilos[cantidad_hilos]->descriptor, NULL, servidor->funcion_handler,
            hilos[cantidad_hilos]
        );

        cantidad_hilos++;
    }

    for(int h = 0; h < cantidad_hilos; h++) {
        pthread_join(hilos[h]->descriptor, NULL);
        close(hilos[h]->cliente);
        free(hilos[h]);
    }
    free(hilos);
    close(servidor->socket);

    return NULL;
}

void crear_servidor_multihilo(ServidorMultihilo *hilo)
{
    if (pthread_create(&hilo->hilo_principal, NULL, hilo_atender_conexiones, hilo) != 0) {
        logger_perror("pthread_create");
        abort();
    }
}
