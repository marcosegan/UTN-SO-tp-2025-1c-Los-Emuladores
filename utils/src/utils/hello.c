#include <utils/hello.h>

t_log *logger;

void saludar(char* quien) {
    printf("Hola desde %s!!\n", quien);
}

/*Esta función crea un archivo .log recibiendo como parametro el nombre que recibira dicho archivo,
el nombre del proceso y el nivel de logging. Esto con el objetivo de poder reutilizar la función en
los distintos modulos*/
void iniciar_logger(char* nombre_log, char*nombre_proceso, char *string_log_level){

    t_log_level enum_log_level = log_level_from_string(string_log_level);
    if (enum_log_level == -1) {
        fprintf(stderr,
                "ERROR iniciar_logger: se intentó establecer LOG_LEVEL=%s pero este no es válido\n",
                string_log_level);
        abort();
    }
    logger = log_create(nombre_log, nombre_proceso, true, enum_log_level);
    if (logger == NULL) {
        char *mensaje_error =
            string_from_format("Error al crear el logger: %s", nombre_log);
        perror(mensaje_error);
        free(mensaje_error);
        abort();
    }
}

void logger_perror(const char *s)
{
    log_error(logger, "%s: %s", s, strerror(errno));
}

/*Esta función crea un config y se puede reutilizar en los distintos modulos*/
t_config* iniciar_config(char* nombre_config){
	t_config* nuevo_config;

    while (true) {
        nuevo_config = config_create(nombre_config);

        if (nuevo_config == NULL) {

            if (errno != ENOENT) {
                // El error no es porque el archivo no exista, sino que puede ser por otra causa.
                perror("iniciar_config: ERROR config_create");
                abort();
            }

            // El error es porque el archivo no existe (No such file or directory)
            // Crear un archivo vacío y reintentar.
            FILE *fd = txt_open_for_append(nombre_config);
            if (fd == NULL) {
                perror(nombre_config);
                abort();
            }
            txt_close_file(fd);
        }
        else return nuevo_config;
    }
}
