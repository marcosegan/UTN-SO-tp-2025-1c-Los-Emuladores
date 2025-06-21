#include "instrucciones.h"

#include <utils/base.h>

#include "mmu.h"

#define DELAY_INSTRUCCIONES 500000

func_instruccion instruccion_noop;
func_instruccion instruccion_write;
func_instruccion instruccion_read;
func_instruccion instruccion_goto;
func_instruccion syscall_io;
func_instruccion syscall_init_proc;
func_instruccion syscall_dump_memory;
func_instruccion syscall_exit;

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
    // Las syscalls se toman como instrucciones también
    {
        .mnemonico = "IO",
        .operandos_esperados = 2,
        .funcion = syscall_io
    },
    {
        .mnemonico = "INIT_PROC",
        .operandos_esperados = 2,
        .funcion = syscall_init_proc
    },
    {
        .mnemonico = "DUMP_MEMORY",
        .operandos_esperados = 0,
        .funcion = syscall_dump_memory
    },
    {
        .mnemonico = "EXIT",
        .operandos_esperados = 0,
        .funcion = syscall_exit
    },
};
const size_t cantidad_instrucciones = TAMANIO_ARRAY(instrucciones_aceptadas);

void instruccion_noop(CPU *restrict cpu, char *operandos[]) {
    log_trace(logger, "Ejecutando NOOP");
    usleep(DELAY_INSTRUCCIONES);
    return;
}

void instruccion_write(CPU *restrict cpu, char *operandos[]) {
    log_trace(logger, "Ejecutando WRITE %s %s", operandos[0], operandos[1]);
    usleep(DELAY_INSTRUCCIONES);

    const t_direccion dir_logica = atoll(operandos[0]);
    const uint32_t tamanio_pagina = cpu->paginacion.tamanio_pagina;

    const t_direccion nro_pagina =
        calcular_nro_pagina(dir_logica, tamanio_pagina);
    const t_direccion desplazamiento =
        calcular_desplazamiento(dir_logica, tamanio_pagina);

    size_t indice_entrada = buscar_entrada_en_cache(&cpu->cache, nro_pagina);
    if (indice_entrada != ENTRADA_CACHE_NO_ENCONTRADA) {
        uint8_t *pagina =
            pagina_de_la_entrada(&cpu->cache, indice_entrada, tamanio_pagina);

        pagina += desplazamiento;

        // Algo se le escribirá a la página xD
        (void)pagina[0];
    }
    else {
        t_direccion dir_fisica = direccion_logica_a_fisica(cpu, dir_logica);

        // Acceso a espacio de usuario
        enviar_string(cpu->socket_memoria, "ESCRIBIR");
        enviar_bytes(cpu->socket_memoria, &dir_fisica, sizeof(dir_fisica));
    }

    return;
}

void instruccion_read(CPU *restrict cpu, char *operandos[]) {
    log_trace(logger, "Ejecutando READ %s %s", operandos[0], operandos[1]);
    usleep(DELAY_INSTRUCCIONES);

    const t_direccion dir_logica = atoll(operandos[0]);
    t_direccion dir_fisica = direccion_logica_a_fisica(cpu, dir_logica);

    return;
}

void instruccion_goto(CPU *restrict cpu, char *operandos[]) {
    log_trace(logger, "Ejecutando GOTO %s", operandos[0]);
    usleep(DELAY_INSTRUCCIONES);

    const unsigned int operando1 = atoll(operandos[0]);

    cpu->ejecucion.pc = operando1;

    // Retrocede el PC para que "no se actualice"
    cpu->ejecucion.pc--;
    return;
}


void syscall_io(CPU *restrict cpu, char *operandos[]) {
    log_trace(logger, "Ejecutando IO %s %s", operandos[0], operandos[1]);
    usleep(DELAY_INSTRUCCIONES);
    return;
}

void syscall_init_proc(CPU *restrict cpu, char *operandos[]) {
    log_trace(logger, "Ejecutando INIT_PROC %s %s", operandos[0], operandos[1]);
    usleep(DELAY_INSTRUCCIONES);
    return;
}

void syscall_dump_memory(CPU *restrict cpu, char *operandos[]) {
    log_trace(logger, "Ejecutando DUMP_MEMORY");
    usleep(DELAY_INSTRUCCIONES);
    return;
}

void syscall_exit(CPU *restrict cpu, char *operandos[]) {
    log_trace(logger, "Ejecutando EXIT");
    usleep(DELAY_INSTRUCCIONES);
    return;
}
