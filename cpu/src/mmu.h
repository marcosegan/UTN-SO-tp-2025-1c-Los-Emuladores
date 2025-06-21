#ifndef CPU_MMU_H_
#define CPU_MMU_H_

#include <utils/base.h>
#include <utils/matematica.h>
#include <utils/sockets.h>

#include "cpu.h"

static inline t_direccion calcular_nro_pagina(t_direccion dir_logica, t_direccion tamanio_pagina) {
    // No es necesario usar floor porque la división entera positiva siempre
    // trunca el resultado.
    return dir_logica / tamanio_pagina;
}
static inline t_direccion calcular_desplazamiento(t_direccion dir_logica, t_direccion tamanio_pagina) {
    return dir_logica % tamanio_pagina;
}

t_direccion direccion_logica_a_fisica(const CPU *cpu, t_direccion dir);

void actualizar_pagina_completa(const CPU *cpu, t_direccion nro_pagina, const void *datos);
void escribir_en_espacio_de_usuario(const CPU *cpu, t_direccion dir_fisica, const void *palabra);

void leer_pagina_completa(const CPU *cpu, t_direccion nro_pagina, void *datos);
void leer_en_espacio_de_usuario(const CPU *cpu, t_direccion dir_fisica, void *palabra);

#endif
