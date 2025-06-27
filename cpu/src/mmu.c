#include "mmu.h"

typedef struct {
    enum {
        ESTADO_CACHE_HIT,
        ESTADO_CACHE_MISS,
    } estado;

    // Cuando se da un CACHE_HIT, su valor queda indefinido
    t_direccion nro_marco;
    // Siempre queda inicializada
    uint8_t *pagina_cache;
} ResultadoPagina;

static ResultadoPagina buscar_pagina(CPU *restrict cpu, t_direccion nro_pagina, bool para_escribir);


static inline t_direccion entrada_nivel_x(
    uint32_t entradas_por_tabla,
    uint32_t cantidad_niveles,
    const t_direccion nro_pagina,
    const t_direccion x
){
    // mmmmmmm DUDOSO
    return (nro_pagina / potencia_u64(10, cantidad_niveles - x)) % entradas_por_tabla;
}

static t_direccion calcular_direccion_fisica
    (uint32_t tamanio_pagina, t_direccion nro_marco, t_direccion desplazamiento)
{
    // Así, no??
    return nro_marco * tamanio_pagina + desplazamiento;
}

static t_direccion buscar_marco_en_tabla_de_paginas(CPU *cpu, t_direccion nro_pagina) {

    const uint32_t cantidad_niveles = cpu->paginacion.cantidad_niveles;
    const uint32_t entradas_por_tabla = cpu->paginacion.entradas_por_tabla;

    // Calcular y enviar a memoria los índices de cada entrada de la tabla de
    // páginas
    //
    // TODO: Por qué tengo que crear los índices en cada operación de
    // entrada/salida en memoria?
    t_direccion *indices_de_entrada;
    const size_t tamanio_buffer = sizeof(*indices_de_entrada)*cantidad_niveles;
    indices_de_entrada = malloc_o_abort(tamanio_buffer);

    for (unsigned nivel = 0; nivel < cantidad_niveles; nivel++) {
        indices_de_entrada[nivel] =
            entrada_nivel_x(entradas_por_tabla, cantidad_niveles, nro_pagina, nivel);
    }

    t_direccion nro_marco;

    enviar_string(cpu->socket_memoria, "TABLA");
    enviar_bytes(cpu->socket_memoria, indices_de_entrada, tamanio_buffer);
    recibir_bytes(cpu->socket_memoria, &nro_marco, sizeof(nro_marco));
    free(indices_de_entrada);

    return nro_marco;
}

static void leer_pagina_en_memoria(const CPU *cpu, t_direccion nro_marco, void *datos) {

    const uint32_t tamanio_pagina = cpu->paginacion.tamanio_pagina;
    const t_direccion dir_fisica = nro_marco*tamanio_pagina;

    enviar_string(cpu->socket_memoria, "LEER PAGINA");
    enviar_bytes(cpu->socket_memoria, &dir_fisica, sizeof(dir_fisica));
    recibir_bytes(cpu->socket_memoria, datos, tamanio_pagina);
}
static void escribir_pagina_en_memoria(const CPU *cpu, t_direccion nro_marco, const void *datos) {

    const uint32_t tamanio_pagina = cpu->paginacion.tamanio_pagina;
    const t_direccion dir_fisica = nro_marco*tamanio_pagina;

    enviar_string(cpu->socket_memoria, "ESCRIBIR PAGINA");
    enviar_bytes(cpu->socket_memoria, &dir_fisica, sizeof(dir_fisica));
    enviar_bytes(cpu->socket_memoria, datos, tamanio_pagina);
}

static ResultadoPagina buscar_pagina(CPU *restrict cpu, t_direccion nro_pagina, bool para_escribir)
{
    ResultadoPagina resultado;
    const uint32_t tamanio_pagina = cpu->paginacion.tamanio_pagina;

    unsigned indice_entrada = buscar_entrada_en_cache(&cpu->cache, nro_pagina);
    if (indice_entrada != CACHE_MISS) {
        log_info(logger, "PID: %u - Cache Hit - Pagina: %lu", cpu->ejecucion.pid, nro_pagina);

        uint8_t *pagina = cache_hit(&cpu->cache, indice_entrada, tamanio_pagina, para_escribir);

        // No actualizo la TLB entonces??
        resultado.estado = ESTADO_CACHE_HIT;
        resultado.pagina_cache = pagina;
        return resultado;
    }
    log_info(logger, "PID: %u - Cache Miss - Pagina: %lu", cpu->ejecucion.pid, nro_pagina);

    int64_t timestamp = temporal_gettime(cpu->timer);

    t_direccion marco;
    { // Obtener número de marco, consultando primero la TLB y luego la tabla de páginas

        const unsigned entrada = buscar_entrada_en_tlb(&cpu->tlb, nro_pagina);

        if (entrada == TLB_MISS) {
            log_info(logger, "PID: %u - TLB MISS - Pagina: %lu", cpu->ejecucion.pid, nro_pagina);

            marco = buscar_marco_en_tabla_de_paginas(cpu, nro_pagina);
            tlb_miss(&cpu->tlb, nro_pagina, marco, timestamp);
        }
        else {
            log_info(logger, "PID: %u - TLB HIT - Pagina: %lu", cpu->ejecucion.pid, nro_pagina);

            marco = tlb_hit(&cpu->tlb, entrada, timestamp);
        }
        log_info(logger,
                "PID: %u - OBTENER MARCO - Página: %lu - Marco: %lu",
                cpu->ejecucion.pid, nro_pagina, marco
        );

        resultado.estado = ESTADO_CACHE_MISS;
        resultado.nro_marco = marco;
    }

    // Cache Miss
    resultado.pagina_cache = cache_miss(&cpu->cache, nro_pagina, tamanio_pagina, para_escribir);
    return resultado;
}

void actualizar_pagina_completa(CPU *cpu, t_direccion nro_pagina, const void *datos) {
    ResultadoPagina resultado = buscar_pagina(cpu, nro_pagina, true);

    if (resultado.estado == ESTADO_CACHE_HIT)
        memcpy(resultado.pagina_cache, datos, cpu->paginacion.tamanio_pagina);
    else {
        escribir_pagina_en_memoria(cpu, resultado.nro_marco, datos);

        // Guardar la página leída en la caché para uso futuro (???)
        memcpy(resultado.pagina_cache, datos, cpu->paginacion.tamanio_pagina);
    }
}
void leer_pagina_completa(CPU *cpu, t_direccion nro_pagina, void *restrict datos) {
    ResultadoPagina resultado = buscar_pagina(cpu, nro_pagina, false);

    if (resultado.estado == ESTADO_CACHE_HIT)
        memcpy(datos, resultado.pagina_cache, cpu->paginacion.tamanio_pagina);
    else {
        leer_pagina_en_memoria(cpu, resultado.nro_marco, datos);

        // Guardar la página leída en la caché para uso futuro
        memcpy(resultado.pagina_cache, datos, cpu->paginacion.tamanio_pagina);
    }
}

static void escribir_en_posicion_de_memoria(const CPU *cpu, t_direccion dir_fisica, const char *palabra) {
    enviar_string(cpu->socket_memoria, "ESCRIBIR");
    {
        uint8_t stream[sizeof(dir_fisica)+sizeof(*palabra)];
        t_tamanio offset = 0;

        agregar_bytes_al_stream(stream, &offset, &dir_fisica, sizeof(dir_fisica));
        agregar_bytes_al_stream(stream, &offset, palabra, sizeof(*palabra));

        enviar_bytes(cpu->socket_memoria, stream, sizeof(stream));
    }

    char *respuesta = recibir_string(cpu->socket_memoria);
    if (strcmp(respuesta, "OK")) {
        log_warning(logger, "Memoria no respondió \"OK\" luego de escribir en el espacio de usuario");
    }

    log_info(logger,
        "PID: %u - Acción: ESCRIBIR - Dirección Física: %lu - Valor: %c",
        cpu->ejecucion.pid, dir_fisica, *palabra
    );
}

void escribir_en_espacio_de_usuario(CPU *cpu, t_direccion dir_logica, const void *palabra) {

    const uint32_t tamanio_pagina = cpu->paginacion.tamanio_pagina;
    const t_direccion nro_pagina = calcular_nro_pagina(dir_logica, tamanio_pagina);
    const t_direccion despl = calcular_desplazamiento(dir_logica, tamanio_pagina);

    ResultadoPagina resultado = buscar_pagina(cpu, nro_pagina, false);

    if (resultado.estado == ESTADO_CACHE_HIT)
        resultado.pagina_cache[despl] = *(uint8_t*)palabra;
    else {
        const t_direccion dir_fisica =
            calcular_direccion_fisica(tamanio_pagina, resultado.nro_marco, despl);

        escribir_en_posicion_de_memoria(cpu, dir_fisica, palabra);

        // Guardar la página leída en la caché para uso futuro
        resultado.pagina_cache[despl] = *(uint8_t*)palabra;
    }
}


static void leer_en_posicion_de_memoria(const CPU *cpu, t_direccion dir_fisica, char *palabra) {

    enviar_string(cpu->socket_memoria, "LEER");
    enviar_bytes(cpu->socket_memoria, &dir_fisica, sizeof(dir_fisica));
    recibir_bytes(cpu->socket_memoria, palabra, 1);

    log_info(logger,
        "PID: %u - Acción: LEER - Dirección Física: %lu - Valor: %c",
        cpu->ejecucion.pid, dir_fisica, *palabra
    );
}

void leer_en_espacio_de_usuario(CPU *restrict cpu, t_direccion dir_logica, void *restrict palabra) {

    const uint32_t tamanio_pagina = cpu->paginacion.tamanio_pagina;
    const t_direccion nro_pagina = calcular_nro_pagina(dir_logica, tamanio_pagina);
    const t_direccion despl = calcular_desplazamiento(dir_logica, tamanio_pagina);

    ResultadoPagina resultado = buscar_pagina(cpu, nro_pagina, false);

    if (resultado.estado == ESTADO_CACHE_HIT)
        *(uint8_t*)palabra = resultado.pagina_cache[despl];
    else {
        const t_direccion dir_fisica =
            calcular_direccion_fisica(tamanio_pagina, resultado.nro_marco, despl);

        leer_en_posicion_de_memoria(cpu, dir_fisica, palabra);

        // Guardar la página leída en la caché para uso futuro
        resultado.pagina_cache[despl] = *(uint8_t*)palabra;
    }
}
