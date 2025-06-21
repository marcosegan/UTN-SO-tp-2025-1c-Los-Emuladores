#ifndef CPU_MMU_H_
#define CPU_MMU_H_

#include <utils/base.h>
#include <utils/matematica.h>
#include <utils/sockets.h>

#include "cpu.h"

t_direccion direccion_logica_a_fisica(const CPU *cpu, t_direccion dir);

#endif
