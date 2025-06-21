/*
 * Representación en memoria del pseudocódigo enviado al cpu para ser ejecutado.
 *
 * Kernel le envía el pseudocódigo a Memoria, y luego Memoria lo convierte en
 * estas estructuras.
 *
 */
#ifndef MEMORIA_PSEUDOCODIGO_H_
#define MEMORIA_PSEUDOCODIGO_H_

#include <utils/base.h>
#include <utils/pcb.h> // struct pid_y_pc

#include <commons/string.h>

#define PROGRAMA_NO_ENCONTRADO ((ssize_t)-1)

/*
 * Estructura de un programa en memoria
 */
typedef struct {
    unsigned pid;
    unsigned pc_del_inicio;
    unsigned cantidad_instrucciones;

    // Accedido como string_array (ver commons/string.h)
    char **instrucciones;
} ProgramaEnMemoria;

/*
 * Array dinámico de programas estructurados en memoria
 */
typedef struct {
    ssize_t reserva_programas;
    ssize_t cantidad_programas;
    ProgramaEnMemoria *programas;
} ArrayProgramas;

static inline void crear_array_programas(ArrayProgramas *this)
{
    this->reserva_programas = 1;
    this->cantidad_programas = 0;
    this->programas = malloc_o_abort(sizeof(*this->programas)*this->reserva_programas);
}
static inline void destruir_array_programas(ArrayProgramas *this)
{
    assert(false && "destruir_array_programas INCOMPLETO");
    free(this->programas);
    this->programas = NULL;
}

ssize_t buscar_programa_en_memoria(unsigned pid, ssize_t cantidad, const ProgramaEnMemoria programas[cantidad]);

char *buscar_instruccion(const ArrayProgramas *memoria, const struct pid_y_pc *parametros);
void agregar_programa(ArrayProgramas *this, ProgramaEnMemoria programa);

#endif
