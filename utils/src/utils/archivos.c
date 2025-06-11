#include "base.h"

#include <fcntl.h>
#include <sys/mman.h>

void crear_directorio(char *nombre) {
    struct stat st = {0};

    if(stat(nombre, &st) == -1) {

        // ENOENT: No existe el directorio o el archivo.
        if (errno != ENOENT) {
            // El error es otro.
            char *mensaje_error = string_from_format("stat %s", nombre);
            perror(mensaje_error);
            free(mensaje_error);
            abort();
        }

        // No existe el directorio. Crearlo.
        if(mkdir(nombre, 0755) == -1) {
            perror(nombre);
            abort();
        }
    }
}

t_buffer abrir_archivo_readonly(const char *ruta) {
    // Abrir archivo en modo read-only (Linux)
    int fd = open(ruta, O_RDONLY);
    if (fd == -1) {
        logger_perror(ruta);
        abort();
    }

    // Obtener tamaño del archivo (Linux)
    struct stat s;
    if(fstat(fd, &s) == -1) {
        logger_perror(ruta);
        abort();
    }
    uint64_t tamanio = s.st_size;

    // Mapear los contenidos del archivo a un buffer (Linux)
    void *buffer = mmap(0, tamanio, PROT_READ, MAP_PRIVATE, fd, 0);
    close(fd);

    if (buffer == MAP_FAILED) {
        logger_perror("abrir_archivo_readonly:mmap");
        abort();
    }

    return (t_buffer){
        .stream = buffer,
        .size = tamanio
    };
}

void cerrar_archivo(t_buffer *buffer) {
    if (munmap(buffer->stream, buffer->size) == -1) {
        logger_perror("cerrar_archivo:munmap");
        abort();
    }
    buffer->stream = NULL;
}
