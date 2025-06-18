/*
 * Funciones para crear conexiones y enviar/recibir datos, y que ante cualquier
 * error finalizan el programa con abort() con un respectivo mensaje de error.
 */
#ifndef UTILS_SOCKETS_H_
#define UTILS_SOCKETS_H_

#include "base.h"

typedef int t_socket;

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
 * Envía una cantidad variable de bytes.
 *
 * bytes puede apuntar a una string. Esto nos permite enviar una string "recortada"
 *
 * La función es compatible con recibir_string()
 */
void enviar_bytes_con_tamanio(t_socket socket_conexion, const void *bytes, const t_tamanio *cantidad_bytes);

/*
 * Envía una string por el socket indicado. El receptor la podrá obtener llamando a recibir_string()
 */
void enviar_string(t_socket socket_conexion, const char *mensaje);

/*
 * Función wrapper para send().
 *
 * Envía una cierta cantidad de bytes por el socket indicado.
 *
 */
void enviar_bytes(t_socket socket_conexion, const void *bytes, t_tamanio cantidad_bytes);

/*
 * Recibir un string por el socket. El emisor nos la trajo llamando a enviar_string().
 *
 * Si se tiene éxito, retorna el string recibido, que debe ser liberado con free().
 * Si la conexión fue cerrada, retorna NULL.
 */
char *recibir_string(t_socket socket_conexion);

/*
 * Función wrapper para recv().
 *
 * Se debe conocer de antemano la cantidad de bytes que recibiremos.
 *
 * Retorna la cantidad de bytes que se recibieron finalmente (casi siempre es
 * igual a cantidad_bytes).
 *
 * Si retorna 0, entonces puede que la conexión se haya cerrado.
 */
ssize_t recibir_bytes(t_socket socket_conexion, void *bytes, t_tamanio cantidad_bytes);

void saludo_como_servidor(t_socket fd_conexion, char *respuesta);
void saludo_como_cliente(t_socket fd_conexion, char *mensaje_inicial);

#endif
