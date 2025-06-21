#include "mmu.h"

static inline t_direccion entrada_nivel_x(
    uint32_t entradas_por_tabla,
    uint32_t cantidad_niveles,
    const t_direccion nro_pagina,
    const t_direccion x
){
    // mmmmmmm DUDOSO
    return (nro_pagina / potencia_u64(10, cantidad_niveles - x)) % entradas_por_tabla;
}

static t_direccion direccion_fisica
    (uint32_t tamanio_pagina, t_direccion nro_marco, t_direccion desplazamiento)
{
    // Así, no??
    return nro_marco * tamanio_pagina + desplazamiento;
}

t_direccion direccion_logica_a_fisica(const CPU *cpu, t_direccion dir) {

    const uint32_t tamanio_pagina = cpu->paginacion.tamanio_pagina;
    const uint32_t cantidad_niveles = cpu->paginacion.cantidad_niveles;
    const uint32_t entradas_por_tabla = cpu->paginacion.entradas_por_tabla;

    // No es necesario usar floor porque la división entera positiva siempre
    // trunca el resultado.
    const t_direccion nro_pagina = calcular_nro_pagina(dir, tamanio_pagina);
    const t_direccion desplazamiento = calcular_desplazamiento(dir, tamanio_pagina);

    t_direccion nro_marco = buscar_en_tlb(nro_pagina, &cpu->tlb);
    if (nro_marco != MARCO_NO_ENCONTRADO)
        return direccion_fisica(tamanio_pagina, nro_marco, desplazamiento);

    { // Calcular y enviar a memoria los índices de cada entrada de la tabla de
      // páginas
        t_direccion *indices_de_entrada;
        const size_t tamanio_buffer = sizeof(*indices_de_entrada)*cantidad_niveles;
        indices_de_entrada = malloc_o_abort(tamanio_buffer);

        for (unsigned nivel = 0; nivel < cantidad_niveles; nivel++) {
            indices_de_entrada[nivel] = entrada_nivel_x(entradas_por_tabla, cantidad_niveles, nro_pagina, nivel);
        }

        enviar_string(cpu->socket_memoria, "TABLA");
        enviar_bytes(cpu->socket_memoria, indices_de_entrada, tamanio_buffer);
    }

    t_direccion nro_de_marco;
    ssize_t recibido = recibir_bytes(cpu->socket_memoria, &nro_de_marco, sizeof(nro_de_marco));
    if (recibido == 0)
        return 0;

    return direccion_fisica(tamanio_pagina, nro_marco, desplazamiento);
}


void actualizar_pagina_completa(const CPU *cpu, t_direccion nro_pagina, const void *datos) {

    const uint32_t tamanio_pagina = cpu->paginacion.tamanio_pagina;

    const uint32_t cantidad_niveles = cpu->paginacion.cantidad_niveles;
    const uint32_t entradas_por_tabla = cpu->paginacion.entradas_por_tabla;

    size_t indice_entrada = buscar_entrada_en_cache(&cpu->cache, nro_pagina);
    if (indice_entrada != ENTRADA_CACHE_NO_ENCONTRADA) {
        uint8_t *pagina =
            pagina_de_la_entrada(&cpu->cache, indice_entrada, tamanio_pagina);

        memcpy(pagina, datos, cpu->paginacion.tamanio_pagina);
        return;
    }

    t_direccion nro_marco = buscar_en_tlb(nro_pagina, &cpu->tlb);
    if (nro_marco != MARCO_NO_ENCONTRADO) {
        const t_direccion dir_fisica = nro_marco*tamanio_pagina;

        enviar_string(cpu->socket_memoria, "ESCRIBIR PAGINA");
        enviar_bytes(cpu->socket_memoria, &dir_fisica, sizeof(dir_fisica));
        enviar_bytes(cpu->socket_memoria, datos, tamanio_pagina);
        return;
    }

    // Calcular y enviar a memoria los índices de cada entrada de la tabla de
    // páginas

    // TODO: Por qué tengo que crear los índices en cada operación de
    // entrada/salida en memoria?
    t_direccion *indices_de_entrada;
    const size_t tamanio_buffer = sizeof(*indices_de_entrada)*cantidad_niveles;
    indices_de_entrada = malloc_o_abort(tamanio_buffer);

    for (unsigned nivel = 0; nivel < cantidad_niveles; nivel++) {
        indices_de_entrada[nivel] = entrada_nivel_x(entradas_por_tabla, cantidad_niveles, nro_pagina, nivel);
    }

    enviar_string(cpu->socket_memoria, "TABLA");
    enviar_bytes(cpu->socket_memoria, indices_de_entrada, tamanio_buffer);
    recibir_bytes(cpu->socket_memoria, &nro_marco, sizeof(nro_marco));

    free(indices_de_entrada);

}

// TODO: Falta que la función busque en la caché y la TLB
void escribir_en_espacio_de_usuario(const CPU *cpu, t_direccion dir_fisica, const void *palabra) {

    enviar_string(cpu->socket_memoria, "ESCRIBIR");
    enviar_bytes(cpu->socket_memoria, &dir_fisica, sizeof(dir_fisica));
    enviar_bytes(cpu->socket_memoria, palabra, 1);

    char *respuesta = recibir_string(cpu->socket_memoria);
    if (strcmp(respuesta, "OK")) {
        log_warning(logger, "Memoria no respondió \"OK\" luego de escribir en el espacio de usuario");
    }
}

void leer_pagina_completa(const CPU *cpu, t_direccion nro_pagina, void *datos) {

    const uint32_t tamanio_pagina = cpu->paginacion.tamanio_pagina;

    const uint32_t cantidad_niveles = cpu->paginacion.cantidad_niveles;
    const uint32_t entradas_por_tabla = cpu->paginacion.entradas_por_tabla;

    size_t indice_entrada = buscar_entrada_en_cache(&cpu->cache, nro_pagina);
    if (indice_entrada != ENTRADA_CACHE_NO_ENCONTRADA) {
        uint8_t *pagina =
            pagina_de_la_entrada(&cpu->cache, indice_entrada, tamanio_pagina);

        memcpy(datos, pagina, cpu->paginacion.tamanio_pagina);
        return;
    }

    t_direccion nro_marco = buscar_en_tlb(nro_pagina, &cpu->tlb);
    if (nro_marco != MARCO_NO_ENCONTRADO) {
        const t_direccion dir_fisica = nro_marco*tamanio_pagina;

        enviar_string(cpu->socket_memoria, "LEER PAGINA");
        enviar_bytes(cpu->socket_memoria, &dir_fisica, sizeof(dir_fisica));
        recibir_bytes(cpu->socket_memoria, datos, tamanio_pagina);
        return;
    }

}
void leer_en_espacio_de_usuario(const CPU *cpu, t_direccion dir_fisica, void *palabra) {
    enviar_string(cpu->socket_memoria, "LEER");
    enviar_bytes(cpu->socket_memoria, &dir_fisica, sizeof(dir_fisica));
    recibir_bytes(cpu->socket_memoria, palabra, 1);
}
