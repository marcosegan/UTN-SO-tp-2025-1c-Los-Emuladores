#ifndef UTILS_SERIALIZACION_H_
#define UTILS_SERIALIZACION_H_

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Struct originalmente pensada para serializar el PCB, pero que se puede
// generalizar a otros usos
typedef struct {
    uint32_t size; // Cuántos bytes tendrá el buffer
    void* stream;  // Buffer real con los datos
} t_buffer;

/* Para serializar con un poquito más de declaratividad.
 *
 * Copia una cierta cantidad de bytes al stream en el offset actual, y luego
 * actualiza el offset para avanzar dentro del stream y poder seguir
 * agregándole datos con el nuevo offset.
 *
 * Es IMPORTANTE que offset tenga un valor asignado antes de llamar a esta función.
 *
 *  EJEMPLO DE USO:
 *
 *      uint8_t *stream = malloc_o_abort(tamanio_total);
 *      uint32_t offset = 0;
 *
 *      agregar_bytes_al_stream(stream, &offset, &dato_a, sizeof(dato_a));
 *      agregar_bytes_al_stream(stream, &offset, &dato_b, sizeof(dato_b));
 *      agregar_bytes_al_stream(stream, &offset, puntero_a_dato, sizeof(*puntero_a_dato));
 *      agregar_bytes_al_stream(stream, &offset, array_dinamico, sizeof(array_dinamico)*cantidad_elementos);
 *      agregar_bytes_al_stream(stream, &offset, &array_estatico, sizeof(array_estatico));
 *
 *      assert(tamanio_total >= offset);
 *
 */
static inline void agregar_bytes_al_stream(void *restrict stream, uint32_t *restrict offset, const void *bytes, size_t cantidad) {
    memcpy( (uint8_t*)stream + *offset, bytes, cantidad );
    *offset += cantidad;
}

/*
 * Operación inversa a agregar_bytes_al_stream, para deserializar.
 */
static inline void tomar_bytes_del_stream(const void *stream, uint32_t *restrict offset, void *restrict bytes, size_t cantidad) {
    memcpy( bytes, (uint8_t*)stream + *offset, cantidad );
    *offset += cantidad;
}

#endif
