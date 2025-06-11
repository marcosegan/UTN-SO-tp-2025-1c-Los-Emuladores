#ifndef UTILS_ARCHIVOS_H_
#define UTILS_ARCHIVOS_H_

#include "base.h"

// Crea un directorio, si es que este no existe.
void crear_directorio(char *nombre);

/*
 * Retorna un buffer que representa todo el contenido del archivo ubicado en
 * ruta (solo lectura).
 *
 * El buffer retornado NO se puede modificar ya que está protegido contra
 * escritura.
 */
t_buffer abrir_archivo_readonly(const char *ruta);

/*
 * Destruye el buffer asignado a un archivo abierto con las funciones de
 * abrir_archivo_xxxx
 */
void cerrar_archivo(t_buffer *buffer);


#endif
