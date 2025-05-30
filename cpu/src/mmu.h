#include <assert.h>
#include <utils/hello.h>
#include <utils/matematica.h>

// TODO: Necesito una función leer_memoria() o pedir_palabra() o similar.
uint64_t pedir_palabra(t_socket socket_memoria, uint64_t direccion_fisica);
uint64_t pedir_palabra(t_socket socket_memoria, uint64_t direccion_fisica) {
    return 0; // Hacé algo ( ;_;)
}

// 10^DIGITOS_ENTRADAS = NRO_ENTRADAS
#define DIGITOS_ENTRADAS 3ull
#define NRO_ENTRADAS 1000ull
#define NRO_NIVELES_PAGINAS 3ull

// 10^DIGITOS_PAGINA = TAMANIO_PAGINA
#define DIGITOS_PAGINA 3ull
#define TAMANIO_PAGINA 1000ull

// Los paréntesis son importantes. Recordar que el preprocesador hace un "copiar-pegar"
#define DIGITOS_DIRECCION (DIGITOS_ENTRADAS*NRO_NIVELES_PAGINAS + DIGITOS_PAGINA)
static_assert(
    DIGITOS_DIRECCION <= 19,
    "Las direcciones logicas de mas de 19 digitos decimales podrian traer problemas porque pueden superar a 2^64-1"
);

//typedef uint64_t t_entrada_pagina;
//typedef t_entrada_pagina t_tabla_paginas[NRO_ENTRADAS];

static inline uint64_t nro_pagina(const uint64_t dir) {
    return dir / TAMANIO_PAGINA;
}

static inline uint64_t entrada_nivel_x(const uint64_t dir, const uint64_t x) {
    return (nro_pagina(dir) / potencia_u64(10, DIGITOS_ENTRADAS - x)) % NRO_ENTRADAS;
}

static inline uint64_t desplazamiento(const uint64_t dir) {
    return dir % TAMANIO_PAGINA;
}

uint64_t direccion_logica_a_fisica(uint64_t dir, uint64_t registro_base_tabla) {

    // La división entera positiva tiene implícito el floor().
    // Mirar la sección MMU de la consigna del módulo CPU si no se entiende lo que digo.

    assert(potencia_u64(10, DIGITOS_ENTRADAS) == NRO_ENTRADAS);
    assert(potencia_u64(10, DIGITOS_PAGINA) == TAMANIO_PAGINA);

    t_socket socket_memoria = 0;

    const uint64_t indice_entrada_0 = entrada_nivel_x(dir, 0);
    const uint64_t indice_entrada_1 = entrada_nivel_x(dir, 1);
    const uint64_t indice_entrada_2 = entrada_nivel_x(dir, 2);

    const uint64_t base_tabla_niv_1 = pedir_palabra(socket_memoria, registro_base_tabla + indice_entrada_0);
    const uint64_t base_tabla_niv_2 = pedir_palabra(socket_memoria, base_tabla_niv_1 + indice_entrada_1);
    const uint64_t base_pagina      = pedir_palabra(socket_memoria, base_tabla_niv_2 + indice_entrada_2);
    const uint64_t direccion_fisica = base_pagina + desplazamiento(dir);

    return direccion_fisica;
}
