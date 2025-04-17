#ifndef UTILS_HELLO_H_
#define UTILS_HELLO_H_

#include <stdlib.h>
#include <stdio.h>
#include <commons/collections/list.h>
#include <commons/log.h>
#include <commons/config.h>
#include <commons/txt.h>
#include <errno.h>
#include <string.h>
#include <netdb.h>

extern t_log *logger;

/**
* @brief Imprime un saludo por consola
* @param quien Módulo desde donde se llama a la función
* @return No devuelve nada
*/
void saludar(char* quien);
void iniciar_logger(char* nombre_log, char*nombre_proceso);
t_config* iniciar_config(char* nombre_config);

typedef int t_socket;
t_socket crear_socket(const char *ip, const char *puerto);

#endif
