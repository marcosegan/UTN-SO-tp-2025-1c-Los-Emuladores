#include "instrucciones.h"

#include <utils/base.h>

func_instruccion instruccion_noop;
func_instruccion instruccion_write;
func_instruccion instruccion_read;
func_instruccion instruccion_goto;

const struct instruccion instrucciones_aceptadas[] = {
    {
        .mnemonico = "NOOP",
        .operandos_esperados = 0,
        .funcion = instruccion_noop
    },
    {
        .mnemonico = "WRITE",
        .operandos_esperados = 2,
        .funcion = instruccion_write
    },
    {
        .mnemonico = "READ",
        .operandos_esperados = 2,
        .funcion = instruccion_read
    },
    {
        .mnemonico = "GOTO",
        .operandos_esperados = 1,
        .funcion = instruccion_goto
    },
};
const size_t cantidad_instrucciones = TAMANIO_ARRAY(instrucciones_aceptadas);

void instruccion_noop(CPU *restrict cpu, char *operandos[]) {
    log_trace(logger, "Ejecutando NOOP");
    usleep(1000000);
    return;
}

void instruccion_write(CPU *restrict cpu, char *operandos[]) {
    log_trace(logger, "Ejecutando WRITE");
    usleep(1000000);
    return;
}

void instruccion_read(CPU *restrict cpu, char *operandos[]) {
    log_trace(logger, "Ejecutando READ");
    usleep(1000000);
    return;
}

void instruccion_goto(CPU *restrict cpu, char *operandos[]) {
    log_trace(logger, "Ejecutando GOTO");
    usleep(1000000);

    // Retrocede el PC para que "no se actualice"
    cpu->ejecucion.pc--;
    return;
}
