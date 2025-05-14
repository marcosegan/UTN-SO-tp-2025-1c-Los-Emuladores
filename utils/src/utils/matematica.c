#include "matematica.h"

uint64_t potencia_u64(uint64_t base, uint64_t exponente) {
    uint64_t resultado = 1;

    while(exponente-- != 0) {
        resultado *= base;
    }
    return resultado;
}

