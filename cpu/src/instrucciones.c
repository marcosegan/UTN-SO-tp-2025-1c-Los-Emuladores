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
    log_info(logger,
            "## PID: %u - Ejecutando: NOOP",
            cpu->ejecucion.pid
    );
    usleep(DELAY_INSTRUCCIONES);
    return;
}


static void microop_entrada_salida(
        CPU *cpu,
        char *datos, t_direccion tamanio_datos,
        t_direccion dir_logica,
        bool escribir
){
    const uint32_t tamanio_pagina = cpu->paginacion.tamanio_pagina;

    t_direccion datos_faltantes = tamanio_datos;

    // Menos de una página (hay fragmentación seguro)
    if (datos_faltantes < tamanio_pagina) {
        while(datos_faltantes) {
            if (escribir)
                escribir_en_espacio_de_usuario(cpu, dir_logica++, datos++);
            else
                leer_en_espacio_de_usuario(cpu, dir_logica++, datos++);
            datos_faltantes--;
        }
        return;
    } else
    { // Una página o más, pero con fragmentación
        const t_direccion despl = calcular_desplazamiento(dir_logica, tamanio_pagina);

        // Si la dirección no está alineada a una página
        if (despl) {
            datos_faltantes -= tamanio_pagina-despl;
            for (t_direccion i = tamanio_pagina-despl; i; i--) {
                if (escribir)
                    escribir_en_espacio_de_usuario(cpu, dir_logica++, datos++);
                else
                    leer_en_espacio_de_usuario(cpu, dir_logica++, datos++);
            }
        }
    }

    // Acá sí o sí tengo que haber quedado alineado a una página (es decir, sin fragmentación)
    assert(calcular_desplazamiento(dir_logica, tamanio_pagina) == 0);

    while(datos_faltantes >= tamanio_pagina) {
        const t_direccion pagina = calcular_nro_pagina(dir_logica, tamanio_pagina);
        if (escribir)
            actualizar_pagina_completa(cpu, pagina, datos);
        else
            leer_pagina_completa(cpu, pagina, datos);

        datos_faltantes -= tamanio_pagina;
        dir_logica += tamanio_pagina;
        datos += tamanio_pagina;
    }

    // Última página fragmentada
    while (datos_faltantes) {
        if (escribir)
            escribir_en_espacio_de_usuario(cpu, dir_logica, datos);
        else
            leer_en_espacio_de_usuario(cpu, dir_logica, datos);

        datos_faltantes--;
        dir_logica++;
        datos++;
    }
}
void instruccion_write(CPU *restrict cpu, char *operandos[]) {
    log_info(logger,
            "## PID: %u - Ejecutando: WRITE - %s - %s",
            cpu->ejecucion.pid, operandos[0], operandos[1]
    );
    usleep(DELAY_INSTRUCCIONES);

    t_direccion dir_logica = atoll(operandos[0]);
    // Ningún operando contiene espacios, por cómo llegan los datos a la función.
    char *datos = operandos[1];
    t_direccion tamanio_datos = strlen(datos);

    microop_entrada_salida(cpu, datos, tamanio_datos, dir_logica, true);
}

void instruccion_read(CPU *restrict cpu, char *operandos[]) {
    log_info(logger,
            "## PID: %u - Ejecutando: READ - %s - %s",
            cpu->ejecucion.pid, operandos[0], operandos[1]
    );
    usleep(DELAY_INSTRUCCIONES);

    const t_direccion dir_logica = atoll(operandos[0]);
    const unsigned tamanio_datos = atoll(operandos[1]);

    // Caracter extra para el '\0'
    char *datos = malloc_o_abort(tamanio_datos+1);

    microop_entrada_salida(cpu, datos, tamanio_datos, dir_logica, false);

    datos[tamanio_datos] = '\0';

    log_debug(logger, "Valor leído por READ (como cstring): %s", datos);

    // xD
    free(datos);
}

void instruccion_goto(CPU *restrict cpu, char *operandos[]) {
    log_info(logger,
            "## PID: %u - Ejecutando: GOTO - %s",
            cpu->ejecucion.pid, operandos[0]
    );
    usleep(DELAY_INSTRUCCIONES);

    const unsigned int operando1 = atoll(operandos[0]);

    cpu->ejecucion.pc = operando1;

    // Retrocede el PC para que "no se actualice"
    cpu->ejecucion.pc--;
    return;
}


void syscall_io(CPU *restrict cpu, char *operandos[]) {
    log_info(logger,
            "## PID: %u - Ejecutando: IO - %s - %s",
            cpu->ejecucion.pid, operandos[0], operandos[1]
    );
    usleep(DELAY_INSTRUCCIONES);
    return;
}

void syscall_init_proc(CPU *restrict cpu, char *operandos[]) {
    log_info(logger,
            "## PID: %u - Ejecutando: INIT_PROC - %s - %s",
            cpu->ejecucion.pid, operandos[0], operandos[1]
    );
    usleep(DELAY_INSTRUCCIONES);
    return;
}

void syscall_dump_memory(CPU *restrict cpu, char *operandos[]) {
    log_info(logger,
            "## PID: %u - Ejecutando: DUMP_MEMORY",
            cpu->ejecucion.pid
    );
    usleep(DELAY_INSTRUCCIONES);
    return;
}

void syscall_exit(CPU *restrict cpu, char *operandos[]) {
    log_info(logger,
            "## PID: %u - Ejecutando: EXIT",
            cpu->ejecucion.pid
    );
    usleep(DELAY_INSTRUCCIONES);
    return;
}
