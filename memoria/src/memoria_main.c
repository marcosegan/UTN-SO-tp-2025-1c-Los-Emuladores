#include <utils/hello.h>
#include <utils/hilos.h>

#include "memoria_init.h"
#include "pseudocodigo.h"

static void atender_kernel(HiloDeRespuesta *hilo) {
    Memoria *const mem = hilo->datos_compartidos;

    while(true) {
        char *orden = recibir_string(hilo->cliente);
        if (orden == NULL)
            break;

        if (!strcmp(orden, "PSEUDOCODIGO")) { // Guardar pseudocódigo

            pthread_mutex_lock(&mem->mutex);

            struct pid_y_pc proceso; recibir_pid_y_pc(hilo->cliente, &proceso);

            ProgramaEnMemoria programa;
            {   /* Estructurar el código como array de instrucciones.
                 *
                 * No se hace ningún procesamiento con las strings de las instrucciones
                 * porque la CPU se encargará de toda la interpretación.
                 */
                char *pseudocodigo = recibir_string(hilo->cliente);
                programa.pid = proceso.pid;
                programa.pc_del_inicio = proceso.pc;
                programa.instrucciones = string_split(pseudocodigo, "\n");
                programa.cantidad_instrucciones = string_array_size(programa.instrucciones)-1;
                free(pseudocodigo);
            }

            agregar_programa(&mem->programas, programa);

            log_trace(logger, "PSEUDOCODIGO [pid=%u, pc=%u]", programa.pid, proceso.pc);
            for (unsigned i = 0; programa.instrucciones[i]; i++) {
                log_trace(logger, "instrucción %u: %s", i, programa.instrucciones[i]);
            }

            pthread_mutex_unlock(&mem->mutex);
        }
        else {
            log_error(logger, "Orden del kernel inválida: %s", orden);
        }
        free(orden);
    }
    log_debug(logger, "Conexión con Kernel cerrada");
}

static void atender_cpu(HiloDeRespuesta *hilo, int identificador) {

    Memoria *const mem = hilo->datos_compartidos;

    while(true) {
        char *orden = recibir_string(hilo->cliente);
        if (orden == NULL)
            break;

        if (!strcmp(orden, "INSTRUCCION")) {

            struct pid_y_pc proceso;

            ssize_t recibidos = recibir_pid_y_pc(hilo->cliente, &proceso);
            if (recibidos == 0)
                break;

            log_trace(logger, "CPU %i pide (PID: %u, PC: %u)", identificador, proceso.pid, proceso.pc);

            pthread_mutex_lock(&mem->mutex);
            const char *instruccion_pedida_por_cpu = buscar_instruccion(&mem->programas, &proceso);
            pthread_mutex_unlock(&mem->mutex);

            log_trace(logger, "Instrucción encontrada: %s", instruccion_pedida_por_cpu);

            enviar_string(hilo->cliente, instruccion_pedida_por_cpu);
        }
        else if (!strcmp(orden, "TABLA")) {
            log_warning(logger, "Orden de CPU no implementada: TABLA");
        }
        else {
            log_error(logger, "Orden del CPU inválida: %s", orden);
        }

        free(orden);
    }
    log_debug(logger, "Conexión con CPU %i cerrada", identificador);
}

void *atender_peticiones(void *arg) {

    HiloDeRespuesta *const hilo = arg;
    Memoria *const mem = hilo->datos_compartidos;

    char *handshake = recibir_string(hilo->cliente);
    if (handshake == NULL)
        return NULL;

    //log_trace(logger, "Handshake: %s", handshake);

    static char saludo_esperado[] = "HOLA SOY ";

    if (!string_starts_with(handshake, saludo_esperado)) {
        log_error(logger, "Handshake inválido: '%s'", handshake);
        goto limpieza;
    }
    char *argumento_hs = handshake+(sizeof(saludo_esperado)-1);

    //log_trace(logger, "Argumento Handshake: %s", argumento_hs);

    if (!strcmp(argumento_hs, "KERNEL")) {
        log_info(logger, "Kernel conectado - FD del socket: %d", hilo->cliente);
        atender_kernel(hilo);
    }
    else if (string_starts_with(argumento_hs, "CPU")) {
        argumento_hs += strlen("CPU");
        int identificador = atoi(argumento_hs);

        // ughh
        OpcionesDePaginacion opciones;
        opciones.cantidad_niveles = mem->config.cantidad_niveles;
        opciones.entradas_por_tabla = mem->config.entradas_por_tabla;
        opciones.tamanio_pagina = mem->config.tam_pagina;

        { // Serializar y enviar
            uint8_t stream[sizeof(opciones)];
            t_tamanio offset = 0;
            agregar_bytes_al_stream(stream, &offset, &opciones.cantidad_niveles, sizeof(opciones.cantidad_niveles));
            agregar_bytes_al_stream(stream, &offset, &opciones.entradas_por_tabla, sizeof(opciones.entradas_por_tabla));
            agregar_bytes_al_stream(stream, &offset, &opciones.tamanio_pagina, sizeof(opciones.tamanio_pagina));

            enviar_bytes(hilo->cliente, &stream, sizeof(stream));
        }

        log_debug(logger, "CPU conectado - Identificador: %d", identificador);
        atender_cpu(hilo, identificador);
    }


limpieza:
    free(handshake);
    return NULL;
}


int main(int argc, char* argv[]) {

    Memoria mem;
    memoria_inicializar(&mem);

    //NUEVO Comunicarse con KERNEL para verificar si hay espacio
    // CONVERTIR EL PUERTO ENTERO A STRING PARA memoria_iniciar_servidor
    char puerto_escucha_str[16]; // Se necesitan por lo menos 10 dígitos más el signo para
                                 // un int de 32 bits.
    snprintf(puerto_escucha_str, sizeof(puerto_escucha_str), "%d", mem.config.puerto_escucha);

    crear_array_programas(&mem.programas);

    // Antes de iniciar cualquier hilo es importante crear los mutex
    pthread_mutex_init(&mem.mutex, NULL);

    // Este servidor atiende las peticiones del Kernel y del CPU.
    // Es un solo server porque se está escuchando en un único puerto.
    ServidorMultihilo server;
    server.socket = crear_socket_servidor(puerto_escucha_str);
    server.funcion_handler = atender_peticiones;
    server.datos_compartidos = &mem;

    crear_servidor_multihilo(&server);

    // Esperar a que finalicen los hilos. Ellos deberían encargarse de cerrar sus
    // conexiones
    int error;
    error = pthread_join(server.hilo_principal, NULL);
    pthread_mutex_destroy(&mem.mutex);

    memoria_destruir(&mem);
    return 0;
}
