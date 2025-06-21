#ifndef CPU_MMU_H_
#define CPU_MMU_H_

#include <utils/base.h>
#include <utils/matematica.h>
#include <utils/sockets.h>

#include "cpu.h"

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

t_direccion direccion_logica_a_fisica(const CPU *cpu, t_direccion dir);

#endif
