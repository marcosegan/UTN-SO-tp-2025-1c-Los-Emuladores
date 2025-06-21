#include "mmu.h"

static inline t_direccion entrada_nivel_x(const t_direccion nro_pagina, const t_direccion x) {
    return (nro_pagina / potencia_u64(10, DIGITOS_ENTRADAS - x)) % NRO_ENTRADAS;
}
static t_direccion direccion_fisica(t_direccion nro_marco, t_direccion desplazamiento) {
    // Así, no??
    return nro_marco * TAMANIO_PAGINA + desplazamiento;
}
t_direccion direccion_logica_a_fisica(const CPU *cpu, t_direccion dir) {

    // LOL
    assert(potencia_u64(10, DIGITOS_ENTRADAS) == NRO_ENTRADAS);
    assert(potencia_u64(10, DIGITOS_PAGINA) == TAMANIO_PAGINA);

    const uint32_t cantidad_niveles = cpu->niveles_paginas;

    // No es necesario usar floor porque la división entera positiva siempre
    // trunca el resultado.
    const t_direccion nro_pagina = dir / TAMANIO_PAGINA;
    const t_direccion desplazamiento = dir % TAMANIO_PAGINA;

    t_direccion nro_marco = buscar_en_tlb(nro_pagina, &cpu->tlb);
    if (nro_marco != MARCO_NO_ENCONTRADO)
        return direccion_fisica(nro_marco, desplazamiento);

    { // Calcular y enviar a memoria los índices de cada entrada de la tabla de
      // páginas
        t_direccion *indices_de_entrada;
        const size_t tamanio_buffer = sizeof(*indices_de_entrada)*cantidad_niveles;
        indices_de_entrada = malloc_o_abort(tamanio_buffer);

        for (unsigned nivel = 0; nivel < cantidad_niveles; nivel++) {
            indices_de_entrada[nivel] = entrada_nivel_x(nro_pagina, nivel);
        }

        enviar_string(cpu->socket_memoria, "TABLA");
        enviar_bytes(cpu->socket_memoria, indices_de_entrada, tamanio_buffer);
    }

    t_direccion nro_de_marco;
    ssize_t recibido = recibir_bytes(cpu->socket_memoria, &nro_de_marco, sizeof(nro_de_marco));
    if (recibido == 0)
        return 0;

    return direccion_fisica(nro_marco, desplazamiento);
}
