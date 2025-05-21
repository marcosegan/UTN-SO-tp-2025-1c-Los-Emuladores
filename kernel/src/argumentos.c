#include "argumentos.h"

// Mostrar un mensaje de ayuda en la salida de errores y finalizar con EXIT_FAILURE, tal como la
// gran mayoría de programas de consola.
static void mostrar_ayuda_y_finalizar(char *ruta_kernel) {
    fprintf(
        stderr,
        "Uso: %s [archivo_pseudocodigo] [tamanio_proceso] [..args]",
        ruta_kernel
    );
    exit(EXIT_FAILURE);
}

struct argumentos procesar_argumentos(int argc, char **argv) {
    if (argc < 3)
        mostrar_ayuda_y_finalizar(*argv);

    return (struct argumentos) {
        .archivo_pseudocodigo = argv[1],
        .tamanio_proceso = atol(argv[2])
    };
}
