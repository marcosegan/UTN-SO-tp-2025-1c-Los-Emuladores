#ifndef CPU_INSTRUCCIONES_H_
#define CPU_INSTRUCCIONES_H_

#include "cpu.h"

typedef void (func_instruccion)(CPU *cpu, char*[]);

/*
 * Podría haber usado un t_dictionary :/
 */
struct instruccion {
    char *mnemonico;
    func_instruccion *funcion;
    unsigned operandos_esperados;
};

extern const struct instruccion instrucciones_aceptadas[];
extern const size_t cantidad_instrucciones;

#endif
