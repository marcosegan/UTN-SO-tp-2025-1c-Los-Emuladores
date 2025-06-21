#include "pseudocodigo.h"

ssize_t buscar_programa_en_memoria(unsigned pid, ssize_t cantidad, const ProgramaEnMemoria programas[cantidad]) {
    // Búsqueda secuencial de toda la vida
    for (ssize_t i = 0; i < cantidad; i++) {
        if (programas[i].pid == pid)
            return i;
    }
    return PROGRAMA_NO_ENCONTRADO;
}

char *buscar_instruccion
    (const ArrayProgramas *memoria, const struct pid_y_pc *parametros)
{
    log_trace(logger, "Llamando a buscar_instruccion habiendo %lu programa(s) cargados", memoria->cantidad_programas);

    ssize_t indice = buscar_programa_en_memoria(parametros->pid, memoria->cantidad_programas, memoria->programas);
    if (indice == PROGRAMA_NO_ENCONTRADO) {
        // Está bien el nombre "Imagen"??
        log_warning(logger, "Imagen del proceso %u no encontrada", parametros->pid);
        return "ERROR: PID INVALIDO";
    }

    const ProgramaEnMemoria *programa = &memoria->programas[indice];

    const unsigned indice_instruccion =
        parametros->pc - programa->pc_del_inicio;

    if (indice_instruccion >= programa->cantidad_instrucciones) {
        log_warning(logger,
                "Instrucción nro. %u fuera de rango (límite=%u)",
                indice_instruccion, programa->cantidad_instrucciones
        );
        return "ERROR: PC INVALIDO";
    }

    return programa->instrucciones[indice_instruccion];
}

void agregar_programa(ArrayProgramas *this, ProgramaEnMemoria programa) {

    log_trace(logger, "Llamando a agregar_programa habiendo %lu programa(s) cargados", this->cantidad_programas);

    ssize_t indice =
        buscar_programa_en_memoria(programa.pid, this->cantidad_programas, this->programas);

    ssize_t destino;

    // Decidir dónde se guarda el código según si ya existe el pid o no. Si ya
    // existe, se sobreescribirá el código guardado
    if (indice == PROGRAMA_NO_ENCONTRADO) {

        // Final del array
        destino = this->cantidad_programas;

        // Expandir array de programas si es necesario
        if (this->cantidad_programas >= this->reserva_programas) {
            this->reserva_programas *= 2;
            this->programas =
                realloc_o_abort(this->programas, sizeof(*this->programas)*this->reserva_programas);
        }
        this->cantidad_programas++;
    }
    else {
        destino = indice;
    }

    this->programas[destino] = programa;
}
