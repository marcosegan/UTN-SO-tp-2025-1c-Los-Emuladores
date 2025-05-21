#ifndef KERNEL_ARGUMENTOS_H_
#define KERNEL_ARGUMENTOS_H_

#include <utils/hello.h>

struct argumentos {
    char *archivo_pseudocodigo;
    unsigned tamanio_proceso;
};
struct argumentos procesar_argumentos(int argc, char **argv);

#endif
