#include <utils/hello.h>
#include <utils/wrappers.h>
#include <ctype.h>

//t_config* config = NULL; (Para comunicacion Kernel - Memoria)

typedef struct {
    t_config *config;
    t_socket socket_servidor_cpu;
} GlobalesKernel;


typedef struct {
    t_socket socket_cpu;
} DatosHiloCPU;

typedef struct {
    pthread_t descriptor;
    DatosHiloCPU datos;
} HiloCPU;


//Se verifica que el String es un numero natural recorriendolo todo y verificando que este solo compuesto de numeros:
bool stringEsNumeroNatural(const char *str) {
    while(isdigit(*str)) {
        ++str;
    }
    if (*str != '\0')
        return false;
    return true;
}

//Esta función recibe el ID de la CPU que se conecta al Kernel, lo guarda  y lo muestra por log:
void comunicacion_cpu(t_socket socket_cpu)
{
    unsigned identificador = -1;

    char *orden = recibir_string(socket_cpu);

    char *token = strtok(orden, " ");

    if (!memcmp(token, "ID", 3)) {

        token = strtok(NULL, " \n");
        if (stringEsNumeroNatural(token)) {
            identificador = atoi(token);
        }

        log_debug(logger, "El identificador de la CPU es %d", identificador);

    }

}

//Se ejecuta un hilo para atender a una CPU:
void *hilo_atender_cpu (void *arg) {

    DatosHiloCPU *data = arg;

    if (data == NULL)
        return NULL;

    comunicacion_cpu(data->socket_cpu);
    close(data->socket_cpu);
    return NULL;
}

//Se escucha conexiones entrantes, acepta una nueva CPU y lanza un nuevo hilo por cada una:
void *hilo_atender_cpus(void *argumento) {

    const GlobalesKernel *glob = argumento;
    if (!glob)
        return NULL;

    size_t reserva_hilos = 1;
    size_t cantidad_hilos = 0;

    // Array de punteros para solucionar un tema con los hilos y el realloc.
    // Se podría haber usado en su lugar la lista enlazada provista por commons,
    // pero qué se yo...
    HiloCPU **hilos_cpus = malloc(reserva_hilos*sizeof(HiloCPU*));

    if (hilos_cpus == NULL) {
        logger_perror("malloc");
        abort();
    }

    const bool kernel_debe_funcionar = true;
    while(kernel_debe_funcionar) {

        if (cantidad_hilos >= reserva_hilos) {
            reserva_hilos *= 2;
            void *nuevo = realloc(hilos_cpus, reserva_hilos*sizeof(HiloCPU*));
            if (!nuevo) {
                logger_perror("realloc");
                abort();
            }
            hilos_cpus = nuevo;
        }

        // Esta dirección de memoria quedará fija en toda la duración del hilo.
        // Esto evita ciertos bugs.
        hilos_cpus[cantidad_hilos] = malloc(sizeof(HiloCPU));
        if (hilos_cpus[cantidad_hilos] == NULL) {
            logger_perror("malloc");
            abort();
        }

        log_debug(logger, "Esperando una nueva CPU");
        hilos_cpus[cantidad_hilos]->datos.socket_cpu =
            aceptar_cliente(glob->socket_servidor_cpu);

        pthread_create(
            &hilos_cpus[cantidad_hilos]->descriptor, NULL, hilo_atender_cpu,
            &hilos_cpus[cantidad_hilos]->datos
        );

        cantidad_hilos++;
    }


    for(int hilo = 0; hilo < cantidad_hilos; hilo++) {
        pthread_join(hilos_cpus[hilo]->descriptor, NULL);
        close(hilos_cpus[hilo]->datos.socket_cpu);
        free(hilos_cpus[hilo]);
    }
    free(hilos_cpus);

    return NULL;
}

int main(int argc, char* argv[]) {

    GlobalesKernel glob = {}; //Se inicializa la estructura global
    glob.config = iniciar_config("kernel.cfg");
    //config = glob.config; (Para comunicacion Kernel - Memoria)

    iniciar_logger("kernel.log","KERNEL", config_get_string_value(glob.config, "LOG_LEVEL"));

    log_debug(logger, "Módulo Kernel iniciado");

    char* puerto_cpu = config_get_string_value(glob.config, "PUERTO_ESCUCHA_DISPATCH"); //CPU
    /*
    char* puerto_io = config_get_string_value(config, "PUERTO_ESCUCHA_IO"); //IO
    char* ip_memoria = config_get_string_value(config, "IP_MEMORIA"); //MEMORIA
    char* puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA"); //MEMORIA
    //*/

    //Kernel como servidor del CPU e IO
    glob.socket_servidor_cpu = crear_socket_servidor(puerto_cpu);
    //t_socket socket_servidor_io = crear_socket_servidor(puerto_io);

    pthread_t hilo_cpu;

    if (pthread_create(&hilo_cpu, NULL, hilo_atender_cpus, &glob) != 0) {
        perror("pthread_create");
        abort();
    }

    int error;

    error = pthread_join(hilo_cpu, NULL);

    //t_socket socket_conexion_io = aceptar_cliente(socket_servidor_io);

    //Kernel como cliente de la Memoria
    //t_socket socket_cliente_memoria = crear_socket_cliente(ip_memoria, puerto_memoria);

    //Mensajes

    /*
    saludo_como_servidor(socket_conexion_io, "Copiado IO, soy el Kernel");

    saludo_como_cliente(socket_cliente_memoria, "Hola Memoria, soy el Kernel");
    //*/

    // Cerrar conexiones
    /*
    close(socket_servidor_io);

    close(socket_conexion_cpu);
    close(socket_conexion_io);

    close(socket_cliente_memoria);
    //*/

    log_debug(logger, "Modulo Kernel finalizado");
    log_destroy(logger);
    config_destroy(glob.config);
    return 0;
}
