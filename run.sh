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
#
# Se debe ejecutar en el directorio raíz del proyecto. Si no, no funciona.


# El comando sed es una especie de "Buscar y Reemplazar" con esteroides (ejem,
# quiero decir, expresiones regulares).
#
# Sintaxis (simplificada) de sed: sed -e <script 1> -e <script 2> ... -e <script n>
#
# Sintaxis de los scripts: "s/<patrón de búsqueda>/<patrón de reemplazo>/<parámetros>"
#
# El primer script resuelve un problema con los colores del texto.
#   - \x1B\[39m es un comando para que la terminal cambie el color del texto al valor predeterminado.
#   - \033\[39m sería otra forma de escribir lo mismo pero que no funciona en sed.
#   - 1B (hexadecimal) = 033 (octal)
#   - Fuente: https://stackoverflow.com/questions/4842424/list-of-ansi-color-escape-sequences#75985833
#
# El segundo script le agrega un prefijo a la salida.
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

    # Se le aplica el prefijo a stdout (1) y a stderr (2)
    "$@" 1> >(aplicarPrefijo) 2> >(aplicarPrefijo >&2)
}

function cartelGrande {
    MENSAJE="$1"
    printf "\n -------- %s -------- \n\n" "$MENSAJE"
}

cartelGrande "COMPILANDO"

# Compilar los proyectos y abortar si alguno falla.
make -C cpu bin/cpu && \
    make -C io bin/io && \
    make -C kernel bin/kernel && \
    make -C memoria bin/memoria || exit

cartelGrande "COMPILACIÓN FINALIZADA"

echo "Apretá CTRL+C cuando quieras finalizar, si el test aún está en ejecución."
read -p "ENTER: Ejecutar test"

cartelGrande "EJECUTANDO"

pushd cpu >/dev/null

ejecutarConPrefijo '[CPU 0] ' bin/cpu 0 &

# Puedo agregar más CPUs :O

#ejecutarConPrefijo '[CPU 1] ' bin/cpu 1 &
#ejecutarConPrefijo '[CPU 2] ' bin/cpu 2 &
#ejecutarConPrefijo '[CPU 3] ' bin/cpu 3 &
#ejecutarConPrefijo '[CPU 4] ' bin/cpu 4 &

popd >/dev/null

pushd io >/dev/null

ejecutarConPrefijo '[I/O] ' bin/io &

popd >/dev/null


pushd kernel >/dev/null

ejecutarConPrefijo '[KERNEL] ' bin/kernel &

popd >/dev/null


pushd memoria >/dev/null

ejecutarConPrefijo '[MEMORIA] ' bin/memoria &

popd >/dev/null

# Esperar a que todos los procesos de fondo finalicen
wait
