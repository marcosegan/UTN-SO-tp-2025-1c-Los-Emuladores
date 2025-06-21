/*
 * Módulo base: Código reutilizado dentro de utils
 */
#ifndef UTILS_BASE_H_
#define UTILS_BASE_H_

// Libraries generales:
#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <pthread.h>
#include <sys/stat.h>
#include <unistd.h>

// Commons library:
#include <commons/collections/list.h>
#include <commons/config.h>
#include <commons/log.h>
#include <commons/string.h>
#include <commons/txt.h>

// Expresión que calcula en tiempo de compilación la cantidad de elementos de un array estático (no dinámico)
#define TAMANIO_ARRAY(x) ( sizeof(x) / sizeof(*(x)) )

// Logger global
extern t_log *logger;

// Para unificar los tipos de datos de los tamaños en los protocolos
typedef uint32_t t_tamanio;

/*
 * Struct originalmente pensada para serializar el PCB, pero que se puede
 * generalizar a otros usos
 */
typedef struct {
    t_tamanio size; // Cuántos bytes tendrá el buffer
    void* stream;  // Buffer real con los datos
} t_buffer;


/*
 * Función wrapper de log_error() que emite una salida similar a perror() de la
 * librería estándar, pero con el logger global
 */
void logger_perror(const char *s);

/*
 * Función wrapper de malloc que aborta la ejecución y loguea error si esta falla.
 */
void *malloc_o_abort(size_t size);

/*
 * Función wrapper de calloc que aborta la ejecución y loguea error si esta falla.
 */
void *calloc_o_abort(size_t nmemb, size_t size);

/*
 * Función wrapper de realloc que aborta la ejecución y loguea error si esta falla.
 */
void *realloc_o_abort(void *ptr, size_t size);

#endif
