#ifndef UTILS_HELLO_H_
#define UTILS_HELLO_H_

#include <stdlib.h>
#include <stdio.h>
#include <utils/sockets.h>
#include <commons/collections/list.h>
#include <commons/log.h>
#include <commons/config.h>
#include <commons/txt.h>
#include <commons/string.h>
#include <errno.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

extern t_log *logger;

/**
* @brief Imprime un saludo por consola
* @param quien Módulo desde donde se llama a la función
* @return No devuelve nada
*/
void saludar(char* quien);

/*
 * El logger se utiliza en todo el código y debe iniciarse antes que lo
 * demás con esta función
 */
void iniciar_logger(char* nombre_log, char*nombre_proceso, char *log_level);

/* iniciar_config NO usa internamente el logger. De esta forma, se puede buscar
 * en la config el LOG_LEVEL y pasarlo como parámetro a la función encargada de
 * iniciar el logger.
 */
t_config* iniciar_config(char* nombre_config);

#endif
