#ifndef UTILS_SOCKETS_H_
#define UTILS_SOCKETS_H_

typedef int t_socket;

t_socket crear_socket_servidor(char* puerto);
t_socket crear_socket_cliente(const char *ip, const char *puerto);
t_socket aceptar_cliente(t_socket fd_escucha);

void enviar_string(t_socket socket_conexion, char *mensaje);


#endif
