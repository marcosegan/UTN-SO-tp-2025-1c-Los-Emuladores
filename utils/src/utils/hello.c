#include <utils/hello.h>

void saludar(char* quien) {
    printf("Hola desde %s!!\n", quien);
}

t_log *iniciar_logger(char* nombre_log, char*nombre_proceso){
    t_log *nuevo_logger = log_create(nombre_log, nombre_proceso, true, LOG_LEVEL_DEBUG);
    if (nuevo_logger == NULL) {
        perror("Error al crear el logger\n");
        exit(EXIT_FAILURE);
    }
    return nuevo_logger;
}

t_config* iniciar_config(t_log *logger){
	t_config* nuevo_config;

    char *config_path = "kernel.cfg";

    while (true) {
        nuevo_config = config_create(config_path);

        if (nuevo_config == NULL) {

            if (errno != ENOENT) {
                // El error no es porque el archivo no exista, sino que puede ser por otra causa.
                log_error(logger, "ERROR config_create: %s", strerror(errno));
                exit(EXIT_FAILURE);
            }

            // El error es porque el archivo no existe (No such file or directory)
            // Crear un archivo vacío y reintentar.
            FILE *fd = txt_open_for_append(config_path);
            if (fd == NULL) {
                perror(config_path);
                exit(EXIT_FAILURE);
            }
            txt_close_file(fd);
        }
        else return nuevo_config;
    }
}