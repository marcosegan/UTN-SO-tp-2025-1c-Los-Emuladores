#include "cpu.h"

static void saludo_cpu(const CPU *cpu) {
    char *handshake = string_from_format("HOLA SOY CPU %i", cpu->identificador);
    enviar_string(cpu->socket_memoria, handshake);
    free(handshake);
}
// TODO: unificar con saludo_cpu ??
static void enviar_identificador(t_socket destino, unsigned identificador)
{
    char *orden = string_from_format("ID %u\n", identificador);
    enviar_string(destino, orden);
    free(orden);
}

void conectar_kernel(CPU *cpu, t_config *config) {

    const char* ip = config_get_string_value(config, "IP_KERNEL");
    const char* puerto_dispatch = config_get_string_value(config, "PUERTO_KERNEL_DISPATCH");
    //const char* puerto_interrupt = config_get_string_value(config, "PUERTO_KERNEL_INTERRUPT");

    cpu->socket_dispatch = crear_socket_cliente(ip, puerto_dispatch);
    //cpu->socket_interrupt = crear_socket_cliente(ip, puerto_interrupt);

    enviar_identificador(cpu->socket_dispatch, cpu->identificador);
    //enviar_identificador(cpu->socket_interrupt, cpu->identificador);
}

void conectar_memoria(CPU *cpu, t_config *config) {
    {
        const char* ip = config_get_string_value(config, "IP_MEMORIA");
        const char* puerto = config_get_string_value(config, "PUERTO_MEMORIA");
        cpu->socket_memoria = crear_socket_cliente(ip, puerto);
    }
    {
        saludo_cpu(cpu);

        uint8_t stream[
            sizeof(cpu->paginacion.cantidad_niveles) +
            sizeof(cpu->paginacion.entradas_por_tabla) +
            sizeof(cpu->paginacion.tamanio_pagina)
        ];
        recibir_bytes(cpu->socket_memoria, &stream, sizeof(stream));

        t_tamanio offset = 0;
        tomar_bytes_del_stream(stream, &offset, &cpu->paginacion.cantidad_niveles, sizeof(cpu->paginacion.cantidad_niveles));
        tomar_bytes_del_stream(stream, &offset, &cpu->paginacion.entradas_por_tabla, sizeof(cpu->paginacion.entradas_por_tabla));
        tomar_bytes_del_stream(stream, &offset, &cpu->paginacion.tamanio_pagina, sizeof(cpu->paginacion.tamanio_pagina));
    }
    {
        const unsigned nro_entradas = config_get_long_value(config, "ENTRADAS_CACHE");
        crear_cache(&cpu->cache, nro_entradas, cpu->paginacion.tamanio_pagina);
    }
}
