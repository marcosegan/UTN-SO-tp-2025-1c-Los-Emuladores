#ifndef UTILS_SOCKETS_H_
#define UTILS_SOCKETS_H_

typedef int t_socket;
typedef unsigned t_longitud_mensaje;

t_socket crear_socket_servidor(char* puerto);
t_socket crear_socket_cliente(const char *ip, const char *puerto);
t_socket aceptar_cliente(t_socket fd_escucha);

void enviar_string(t_socket socket_conexion, char *mensaje);
void enviar_bytes(t_socket socket_conexion, const void *bytes, t_longitud_mensaje cantidad_bytes);

/*
 * Retorna el string recibido, Ã©ste debe ser liberado con free()
 */
char *recibir_string(t_socket socket_conexion);
void recibir_bytes(t_socket socket_conexion, void *bytes, t_longitud_mensaje cantidad_bytes);

void saludo_como_servidor(t_socket fd_conexion, char *respuesta);
void saludo_como_cliente(t_socket fd_conexion, char *mensaje_inicial);

#endif