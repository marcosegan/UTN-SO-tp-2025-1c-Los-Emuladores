#ifndef UTILS_WRAPPERS_H_
#define UTILS_WRAPPERS_H_

#include <utils/hello.h>

/*
 * Función wrapper de log_error() que emite una salida similar a perror() de la
 * librería estándar
 */
void logger_perror(const char *s);

/*
 * Función wrapper de malloc que aborta la ejecución y loguea error si esta falla.
 */
void *malloc_o_abort(size_t size);

/*
 * Función wrapper de realloc que aborta la ejecución y loguea error si esta falla.
 */
void *realloc_o_abort(void *ptr, size_t size);

#endif
