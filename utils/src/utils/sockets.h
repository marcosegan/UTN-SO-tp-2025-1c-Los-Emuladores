#ifndef UTILS_SOCKETS_H_
#define UTILS_SOCKETS_H_

typedef int t_socket;
typedef unsigned t_longitud_mensaje;


/*
 * Crea un socket de escucha para atender a los clientes que se quieran conectar.
 *
 * Retorna el socket de escucha.
 */
t_socket crear_socket_servidor(const char* puerto);

/*
 * Función wrapper para accept().
 *
 * Espera a que un cliente se conecte a nuestro socket.
 *
 * Retorna el socket del cliente conectado.
 *
 * Esta función es bloqueante.
 */
t_socket aceptar_cliente(t_socket fd_escucha);


/*
 * Crea un socket commo cliente y luego intenta conectarse al servidor en ip:puerto.
 *
 * Si el servidor no responde en cierto tiempo, se aborta la ejecución.
 *
 * Esta función es bloqueante.
 */
t_socket crear_socket_cliente(const char *ip, const char *puerto);


/*
 * Envía una string por el socket indicado. El receptor la podrá obtener llamando a recibir_string()
 */
void enviar_string(t_socket socket_conexion, char *mensaje);

/*
 * Función wrapper para send().
 *
 * Envía una cierta cantidad de bytes por el socket indicado.
 *
 */
void enviar_bytes(t_socket socket_conexion, const void *bytes, t_longitud_mensaje cantidad_bytes);

/*
 * Recibir un string por el socket. El emisor nos la trajo llamando a enviar_string().
 *
 * Retorna el string recibido, éste debe ser liberado con free().
 */
char *recibir_string(t_socket socket_conexion);

/*
 * Función wrapper para recv().
 *
 * Se debe conocer de antemano la cantidad de bytes que recibiremos.
 */
void recibir_bytes(t_socket socket_conexion, void *bytes, t_longitud_mensaje cantidad_bytes);

void saludo_como_servidor(t_socket fd_conexion, char *respuesta);
void saludo_como_cliente(t_socket fd_conexion, char *mensaje_inicial);

#endif
