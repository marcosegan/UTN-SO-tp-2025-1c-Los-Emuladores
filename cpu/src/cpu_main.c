#include <utils/hello.h>
#include "cpu.h"
#include "instrucciones.h"
#include "mmu.h"

unsigned obtener_identificador(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s [identificador]\n", *argv);
        exit(1);
    }
    return atoi(argv[1]);
}

void enviar_identificador(t_socket destino, unsigned identificador)
{
    char *orden = string_from_format("ID %u\n", identificador);
    enviar_string(destino, orden);
    free(orden);
}


char *pedir_instruccion(t_socket socket_memoria, const struct pid_y_pc *proceso) {

    // Enviar el identificador de la petición
    enviar_string(socket_memoria, "INSTRUCCION");

    // Serializar y enviar el PID y el PC como parámetros de la petición
    enviar_pid_y_pc(socket_memoria, proceso);

    // Recibir la instrucción como respuesta de la memoria
    return recibir_string(socket_memoria);
}

void ejecutar(char *instruccion, const struct instruccion *inst, CPU *restrict cpu) {

    char *ptr = instruccion;
    ptr += string_length(inst->mnemonico);

    char **operandos = string_split(ptr, " ");

    // El primer elemento es una string vacía (¿por quéee?)
    const int cant = string_array_size(operandos)-1;

    if (cant != inst->operandos_esperados) {
        log_warning(logger, "Ignorando instrucción inválida: %s", instruccion);
        string_array_destroy(operandos);
        return;
    }
    (*inst->funcion)(cpu, operandos+1);
    cpu->ejecucion.pc++;
    string_array_destroy(operandos);
}


int main(int argc, char* argv[]) {

    static char *archivo_cfg = "cpu.cfg";

    CPU cpu = {};
    t_config *config = iniciar_config(archivo_cfg);

    // Inicializar CPU
    cpu.identificador = obtener_identificador(argc, argv);
    inicializar_tlb(&cpu.tlb, config, archivo_cfg);

    char *nombre_cpu = string_from_format("CPU %i", cpu.identificador);

    { // Iniciar el logger con un nombre que contenga al identificador.

        crear_directorio("log");
        char *log_filename = string_from_format("log/cpu%u.log", cpu.identificador);
        char *log_level = config_get_string_value(config, "LOG_LEVEL");
        iniciar_logger(log_filename, nombre_cpu, log_level);

        free(log_filename);
    }
    log_debug(logger, "Módulo %s iniciado", nombre_cpu);

    { // Conexión a Kernel
        char* ip_kernel = config_get_string_value(config, "IP_KERNEL");
        char* puerto_kernel = config_get_string_value(config, "PUERTO_KERNEL_DISPATCH");
        cpu.socket_kernel = crear_socket_cliente(ip_kernel, puerto_kernel);
    }
    enviar_identificador(cpu.socket_kernel, cpu.identificador);

    { // Conexión a Memoria
        char* ip_memoria = config_get_string_value(config, "IP_MEMORIA");
        char* puerto_memoria = config_get_string_value(config, "PUERTO_MEMORIA");
        cpu.socket_memoria = crear_socket_cliente(ip_memoria, puerto_memoria);
    }

    {
        char *handshake = string_from_format("HOLA SOY CPU %i", cpu.identificador);
        enviar_string(cpu.socket_memoria, handshake);
        free(handshake);

        uint8_t stream[
            sizeof(cpu.paginacion.cantidad_niveles) +
            sizeof(cpu.paginacion.entradas_por_tabla) +
            sizeof(cpu.paginacion.tamanio_pagina)
        ];
        recibir_bytes(cpu.socket_memoria, &stream, sizeof(stream));

        t_tamanio offset = 0;
        tomar_bytes_del_stream(stream, &offset, &cpu.paginacion.cantidad_niveles, sizeof(cpu.paginacion.cantidad_niveles));
        tomar_bytes_del_stream(stream, &offset, &cpu.paginacion.entradas_por_tabla, sizeof(cpu.paginacion.entradas_por_tabla));
        tomar_bytes_del_stream(stream, &offset, &cpu.paginacion.tamanio_pagina, sizeof(cpu.paginacion.tamanio_pagina));
    }
    {
        const unsigned nro_entradas = config_get_long_value(config, "ENTRADAS_CACHE");
        crear_cache(&cpu.cache, nro_entradas, cpu.paginacion.tamanio_pagina);
    }

    // Conexiones establecidas

    cpu.timer = temporal_create();

    ssize_t recibidos = recibir_pid_y_pc(cpu.socket_kernel, &cpu.ejecucion);
    if (!recibidos) {
        log_error(logger, "Conexión con kernel cerrada");
    }
    log_debug(logger, "PID: %u, PC: %x", cpu.ejecucion.pid, cpu.ejecucion.pc);

    // Ciclo de instrucción
    while (true) {

        // Fetch
        char *instruccion = pedir_instruccion(cpu.socket_memoria, &cpu.ejecucion);
        if (instruccion == NULL) {
            log_error(logger, "Conexión con memoria cerrada");
            break;
        }
        if (string_starts_with(instruccion, "ERROR")) {
            // Fingir demencia y esperar que la próxima salga mejor
            usleep(100*1000);
            continue;
        }
        log_info(logger, "## PID: %u - FETCH - Program Counter: %u", cpu.ejecucion.pid, cpu.ejecucion.pc);
        log_debug(logger, "instrucción recibida: %s", instruccion);

        // Decode / Execute

        // Decode: búsqueda secuencial sobre un índice de instrucciones
        unsigned i;
        for(i = 0; i < cantidad_instrucciones; i++) {

            const struct instruccion inst = instrucciones_aceptadas[i];

            if (string_starts_with(instruccion, inst.mnemonico)) {
                // Execute: invocar un puntero a función
                ejecutar(instruccion, &inst, &cpu);
                break;
            }
        }
        if (i == cantidad_instrucciones) {
            log_error(logger, "Instrucción inválida: %s", instruccion);
            break;
        }
        free(instruccion);

        // Check interrupt

        // (?)
    }

    // Cerrar conexiones
    close(cpu.socket_kernel);
    close(cpu.socket_memoria);

    temporal_destroy(cpu.timer);

    log_debug(logger, "Módulo %s finalizado", nombre_cpu);
    free(nombre_cpu);
    log_destroy(logger);
    config_destroy(config);
    return 0;
}
