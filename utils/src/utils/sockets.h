#ifndef UTILS_SOCKETS_H_
#define UTILS_SOCKETS_H_
#include  <utils/hello.h>

t_socket crear_socket_servidor(char* puerto);
int aceptar_cliente(int fd_escucha);
t_socket crear_socket_cliente(const char *ip, const char *puerto);

#endif