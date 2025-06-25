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

    // Ningún operando contiene espacios, por cómo llegan los datos a la función.
    const char *datos_a_escribir = operandos[1];
    size_t tamanio_datos_a_escribir = strlen(datos_a_escribir);

    // Divido los datos a escribir en páginas completas y páginas parciales
    // (fragmentadas internamente)
    //
    // OJO: No tuve en cuenta el desplazamiento inicial
    const unsigned paginas_completas_a_escribir =
        tamanio_datos_a_escribir / tamanio_pagina;

    const unsigned datos_en_ultima_pagina =
        tamanio_datos_a_escribir % tamanio_pagina;

    const t_direccion nro_pagina =
        calcular_nro_pagina(dir_logica, tamanio_pagina);

    const t_direccion desplazamiento =
        calcular_desplazamiento(dir_logica, tamanio_pagina);

    /*
    // Luego escribir byte por byte si la última página está fragmentada
    for (unsigned desplazamiento = 0; desplazamiento < datos_en_ultima_pagina; desplazamiento++) {
        const t_direccion dir_fisica = (nro_pagina+paginas_completas_a_escribir)*tamanio_pagina+desplazamiento;
        const char *palabra = datos_a_escribir+paginas_completas_a_escribir*tamanio_pagina+desplazamiento;
        escribir_en_espacio_de_usuario(cpu, dir_fisica, palabra);
    }
    //*/
    // Escribir todas las páginas completas posibles
    for (unsigned i = 0; i < paginas_completas_a_escribir; i++) {
        actualizar_pagina_completa(cpu, nro_pagina, datos_a_escribir+i*tamanio_pagina);
    }
    // Luego escribir byte por byte si la última página está fragmentada
    for (unsigned desplazamiento = 0; desplazamiento < datos_en_ultima_pagina; desplazamiento++) {
        const t_direccion dir_fisica = (nro_pagina+paginas_completas_a_escribir)*tamanio_pagina+desplazamiento;
        const char *palabra = datos_a_escribir+paginas_completas_a_escribir*tamanio_pagina+desplazamiento;
        escribir_en_espacio_de_usuario(cpu, dir_fisica, palabra);
    }
}

// Todo este código es muy parecido al de WRITE, así que seguramente lo una más adelante
void instruccion_read(CPU *restrict cpu, char *operandos[]) {
    log_trace(logger, "Ejecutando READ %s %s", operandos[0], operandos[1]);
    usleep(DELAY_INSTRUCCIONES);

    const t_direccion dir_logica = atoll(operandos[0]);
    const unsigned tamanio_datos = atoll(operandos[1]);

    // LOL voy a tener que hacer todo el quilombo de conversión solo para el log???
    const t_direccion dir_fisica = dir_logica;

    const uint32_t tamanio_pagina = cpu->paginacion.tamanio_pagina;

    const t_direccion nro_pagina =
        calcular_nro_pagina(dir_logica, tamanio_pagina);

    const t_direccion desplazamiento =
        calcular_desplazamiento(dir_logica, tamanio_pagina);

    const unsigned paginas_completas_a_leer =
        tamanio_datos / tamanio_pagina;

    const unsigned datos_en_ultima_pagina =
        tamanio_datos % tamanio_pagina;

    // Caracter extra para el '\0'
    char *datos_a_leer = malloc_o_abort(tamanio_datos+1);

    // Leer todas las páginas completas posibles
    for (unsigned i = 0; i < paginas_completas_a_leer; i++) {
        leer_pagina_completa(cpu, nro_pagina, datos_a_leer+i*tamanio_pagina);
    }
    // Luego leer byte por byte si la última página está fragmentada
    for (unsigned desplazamiento = 0; desplazamiento < datos_en_ultima_pagina; desplazamiento++) {
        const t_direccion dir_fisica = (nro_pagina+paginas_completas_a_leer)*tamanio_pagina+desplazamiento;
        char *palabra = datos_a_leer+paginas_completas_a_leer*tamanio_pagina+desplazamiento;
        leer_en_espacio_de_usuario(cpu, dir_fisica, palabra);
    }

    datos_a_leer[tamanio_datos] = '\0';

    log_info(logger,
        "PID: %u - Acción: LEER - Dirección Física: %lu - Valor: %s",
        cpu->ejecucion.pid, dir_fisica, datos_a_leer
    );

    free(datos_a_leer);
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
