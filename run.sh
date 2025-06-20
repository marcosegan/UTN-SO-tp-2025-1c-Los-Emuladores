#!/bin/bash
#
# Script para compilar y ejecutar todos los módulos a la vez y así poder
# testear cambios en el código con más rapidez.
#
# Esto debería ayudar a agilizar las pruebas, en casos donde sea necesario
# repetir muchas veces el proceso de cambiar algunas líneas de código y luego
# compilar y ejecutar todo para verificar que funciona correctamente.
#
# Lo malo es que con este script todos los módulos se ejecutan en la misma
# consola y se hace un lío. Por lo menos la salida indica de dónde proviene
# todo.
#
# Uso: ./run.sh
#      ./run.sh -modulos=cpu,kernel,io,memoria
#
# Se debe ejecutar en el directorio raíz del proyecto. Si no, no funciona.

# Valores predeterminados: Se ejecutan todos los módulos
RUN_CPU=1
RUN_IO=1
RUN_KERNEL=1
RUN_MEMORIA=1

CANTIDAD_CPUS=4

SALIDA_CPU=/dev/stdout
SALIDA_IO=/dev/stdout
SALIDA_KERNEL=/dev/stdout
SALIDA_MEMORIA=/dev/stdout

function error_modulo_desconocido () {
    modulo="$1"

    printf \
"ERROR: módulo desconocido: %s\n"\
"Posibles módulos: cpu,io,kernel,memoria\n" \
    "$modulo" >&2
    exit 1
}

unset BORRAR_LOGS

# Procesar argumentos de consola
for arg in "$@" ; do

    case "$arg" in
        -modulos=*)
            unset RUN_CPU
            unset RUN_IO
            unset RUN_KERNEL
            unset RUN_MEMORIA

            arg="${arg/-modulos=/}"

            IFS=',' arg=( $arg )
            IFS=$' \t\n'

            for modulo in ${arg[*]} ; do
                case "$modulo" in
                    cpu)
                        RUN_CPU=1
                        ;;
                    io)
                        RUN_IO=1
                        ;;
                    kernel)
                        RUN_KERNEL=1
                        ;;
                    memoria)
                        RUN_MEMORIA=1
                        ;;
                    *)
                        error_modulo_desconocido "$modulo"
                        ;;
                esac
            done
            ;;
        -cpus=*)
            arg="${arg/-cpus=/}"
            CANTIDAD_CPUS=$arg
            ;;
        -mostrar=*)
            SALIDA_CPU=/dev/null
            SALIDA_IO=/dev/null
            SALIDA_KERNEL=/dev/null
            SALIDA_MEMORIA=/dev/null

            arg="${arg/-mostrar=/}"

            IFS=',' arg=( $arg )
            IFS=$' \t\n'

            for modulo in ${arg[*]} ; do
                case "$modulo" in
                    cpu)
                        SALIDA_CPU=/dev/stdout
                        ;;
                    io)
                        SALIDA_IO=/dev/stdout
                        ;;
                    kernel)
                        SALIDA_KERNEL=/dev/stdout
                        ;;
                    memoria)
                        SALIDA_MEMORIA=/dev/stdout
                        ;;
                    *)
                        error_modulo_desconocido "$modulo"
                        ;;
                esac
            done
            ;;
        -borrar-logs)
            find -iname '*.log' -exec rm -v \{\} \;
            ;;
        *)
            printf \
"Uso: %s [opciones..]\n"\
"  OPCIONES Y VALORES PREDETERMINADOS:\n"\
"     -borrar-logs                    Borrar todos los logs antes de iniciar\n"\
"     -cpus=4                         Cantidad de CPUs a simular\n"\
"     -modulos=cpu,io,kernel,memoria  Elegir los módulos que se ejecutan (tener en cuenta que todos dependen entre sí)\n"\
"     -mostrar=cpu,io,kernel,memoria  Filtra los logs que se muestran en consola (no afecta a los archivos .log)\n"\
            "$0" \
                >&2
            exit 1
            ;;
    esac
done

# El comando sed es una especie de "Buscar y Reemplazar" con esteroides (ejem,
# quiero decir, expresiones regulares).
#
# Sintaxis (simplificada) de sed: sed -e <script 1> -e <script 2> ... -e <script n>
#
# Sintaxis (también simplificada) de los scripts: "s/<patrón de búsqueda>/<patrón de reemplazo>/<parámetros>"
#
# El primer script resuelve un problema con los colores del texto.
#   - \x1B\[39m es un comando para que la terminal cambie el color del texto al valor predeterminado.
#   - \033\[39m sería otra forma de escribir lo mismo pero que no funciona en sed.
#   - 1B (hexadecimal) = 033 (octal)
#   - Fuente: https://stackoverflow.com/questions/4842424/list-of-ansi-color-escape-sequences#75985833
#
# El segundo script le agrega un prefijo a cada línea de la salida.
#
function aplicarPrefijo {
    sed -e "s/$/\x1B\[39m/" -e "s/^/$PREFIJO/"
}

# Fuente: https://stackoverflow.com/questions/49507429/prefix-for-command-output
#
# Ejecuta un programa, pero cada línea de texto que salga en consola tendrá un
# prefijo para indicar el nombre del proceso que la originó.
#
# Funciona con la salida estándar (stdout) y también con la salida para errores
# (stderr).
#
function ejecutarConPrefijo {
    PREFIJO="$1"
    shift

    # "Escape sequence" para que el comando sed (utilizado en aplicarPrefijo)
    # interprete a '/' como un dato y no como un separador
    PREFIJO="${PREFIJO/\//\\/}"

    # stdbuf controla el tipo de "buffering" de la consola. Cuando se imprime
    # algo en pantalla, la consola recibe una secuencia de caracteres y ella
    # decide en qué momento mostrarlos según el buffering.
    #
    # Hay 3 modos de buffering para elegir:
    #   * Unbuffered (buffering desactivado):
    #       Los caracteres que llegan a la consola se muestran inmediatamente.
    #
    #   * Line buffered:
    #       Se espera a completar una línea de texto con '\n' antes de mostrar
    #       los caracteres.
    #
    #   * Fully buffered:
    #       No usado en consolas, pero sí en otros medios, por ej. en archivos.
    #       Los caracteres se transmiten en bloques de tamaño fijo (ej: 4KiB)
    #
    # El problema era que al estar redireccionando la salida, la consola pasaba
    # automáticamente a Fully Buffered porque asumía que se iba a un archivo.
    #
    # En este caso da lo mismo usar Unbuffered o Line Buffered, porque de todas
    # formas se usa la función aplicarPrefijo que trabaja línea por línea. Pero
    # la ventaja del Line Buffering es que tiene mejor rendimiento (en teoría).
    #
    # Entonces con `stdbuf -oL -eL <comando>` se fuerza el Line Buffering.
    #
    # "$@" en este caso representa el programa a ejecutar con todos sus
    # argumentos.
    #
    # Se le aplica el prefijo a stdout (1) y a stderr (2)
    #
    stdbuf -oL -eL "$@" 1> >(aplicarPrefijo) 2> >(aplicarPrefijo >&2)
}

function cartelGrande {
    MENSAJE="$1"
    printf "\n -------- %s -------- \n\n" "$MENSAJE"
}

cartelGrande "COMPILANDO"

# Compilar los proyectos y abortar si alguno falla.
make || exit

cartelGrande "COMPILACIÓN FINALIZADA"

echo "Apretá CTRL+C cuando quieras finalizar, si el test aún está en ejecución."
read -p "ENTER: Ejecutar test"

cartelGrande "EJECUTANDO"

function nombre_cpu () {
    identificador="$1"
    printf '[CPU %s] ' "$identificador"
}

# Lanzar el/los proceso(s) del módulo CPU
if [ -v RUN_CPU ] ; then

    pushd cpu >/dev/null

    for (( id = 0; id < (CANTIDAD_CPUS); id++ ))
    do
        ejecutarConPrefijo "$(nombre_cpu $id)" bin/cpu $id >$SALIDA_CPU &
    done

    popd >/dev/null

fi

# Lanzar el/los proceso(s) del módulo IO
if [ -v RUN_IO ] ; then

    pushd io >/dev/null

    # Va a haber que cambiar esto en algún momento
    ejecutarConPrefijo '[I/O] ' bin/io 'Impresora' >$SALIDA_IO &
    ejecutarConPrefijo '[I/O] ' bin/io 'Monitor' >$SALIDA_IO &

    popd >/dev/null

fi

# Lanzar el proceso del módulo Kernel
if [ -v RUN_KERNEL ] ; then

    pushd kernel >/dev/null

    ejecutarConPrefijo '[KERNEL] ' bin/kernel 'pseudocodigo_ejemplo.txt' 10 >$SALIDA_KERNEL &

    popd >/dev/null

fi

# Lanzar el proceso del módulo Memoria
if [ -v RUN_MEMORIA ] ; then

    pushd memoria >/dev/null

    ejecutarConPrefijo '[MEMORIA] ' bin/memoria >$SALIDA_MEMORIA &

    popd >/dev/null

fi

# Esperar a que todos los procesos de fondo finalicen antes de devolverle el
# control de la shell al usuario.
wait
