# Laboratorio 11 - Linux Syscalls

## Descripción

Este repositorio contiene el desarrollo del Laboratorio 11 del curso de Sistemas Computacionales, enfocado en el uso y análisis de llamadas al sistema en Linux.

El laboratorio permite observar cómo un programa de usuario interactúa con el kernel mediante syscalls como `open`, `read`, `write` y `close`. Para el análisis se utilizó la herramienta `strace`, que permite visualizar las llamadas al sistema ejecutadas por un programa.

---

## Objetivos del laboratorio

- Comprender qué es una llamada al sistema en Linux.
- Identificar syscalls comunes como `open`, `openat`, `read`, `write` y `close`.
- Usar `strace` para analizar el comportamiento de comandos y programas.
- Implementar programas en C que utilicen syscalls directamente.
- Comparar el uso de funciones de biblioteca, como `printf`, con llamadas directas al sistema.
- Manejar errores al trabajar con archivos desde programas en C.

---

## Entorno utilizado

- Sistema operativo: Ubuntu/WSL
- Editor de código: Visual Studio Code
- Compilador: GCC
- Herramienta de monitoreo: strace
- Lenguaje: C

---

## Archivos del repositorio

| Archivo | Descripción |
|---|---|
| `hola.txt` | Archivo de texto usado para las pruebas de lectura. Contiene el texto `Hola mundo`. |
| `hola_syscall.c` | Programa en C que imprime un mensaje utilizando directamente `syscall(SYS_write)`. |
| `hola_syscall` | Archivo ejecutable generado al compilar `hola_syscall.c`. |
| `hola_printf.c` | Programa en C que imprime un mensaje utilizando la función de biblioteca `printf`. |
| `hola_printf` | Archivo ejecutable generado al compilar `hola_printf.c`. |
| `leer_archivo.c` | Programa en C que abre, lee, escribe y cierra un archivo usando syscalls directas. También maneja errores si el archivo no existe. |
| `leer_archivo` | Archivo ejecutable generado al compilar `leer_archivo.c`. |
| `lab 11 _condor.docx` | Informe final del laboratorio con el desarrollo, capturas y respuestas de los experimentos. |
| `README.md` | Archivo de documentación del repositorio. |

---

## Experimento 1: Syscalls con strace

En este experimento se creó un archivo de texto simple y luego se analizó el comando `cat` mediante `strace`.

### Comandos utilizados

```bash
echo "Hola mundo" > hola.txt
cat hola.txt
strace cat hola.txt
```

### Syscalls observadas

Durante la ejecución de `strace cat hola.txt`, se observaron llamadas al sistema como:

```text
openat(...)
read(...)
write(...)
close(...)
```

### Análisis

- `openat`: abre el archivo `hola.txt`.
- `read`: lee el contenido del archivo.
- `write`: imprime el contenido en la salida estándar.
- `close`: cierra el descriptor del archivo abierto.

Este experimento permitió comprobar que comandos aparentemente simples, como `cat`, realizan varias llamadas al sistema para interactuar con archivos y mostrar información en pantalla.

---

## Experimento 2: Programa con syscalls directas

En este experimento se implementó un programa en C que usa directamente la syscall `write` para imprimir un mensaje en pantalla.

### Archivo: `hola_syscall.c`

```c
#include <unistd.h>
#include <sys/syscall.h>

int main() {
    const char *msg = "Hola desde syscall!\n";
    syscall(SYS_write, 1, msg, 20);
    return 0;
}
```

### Compilación y ejecución

```bash
gcc -o hola_syscall hola_syscall.c
./hola_syscall
strace ./hola_syscall
```

### Comparación con `printf`

También se implementó un programa que utiliza `printf`.

### Archivo: `hola_printf.c`

```c
#include <stdio.h>

int main() {
    printf("Hola desde printf!\n");
    return 0;
}
```

### Compilación y ejecución

```bash
gcc -o hola_printf hola_printf.c
./hola_printf
strace ./hola_printf
```

### Comparación filtrando la syscall `write`

```bash
strace -e trace=write ./hola_syscall
strace -e trace=write ./hola_printf
```

### Análisis

El programa `hola_syscall.c` invoca directamente la syscall `write`, enviando el mensaje a la salida estándar.

El programa `hola_printf.c`, en cambio, utiliza una función de biblioteca de C. Aunque `printf` finalmente usa `write` para imprimir en pantalla, antes puede realizar operaciones adicionales propias de la biblioteca estándar, como manejo de buffers y formato de salida.

La comparación permite diferenciar entre una llamada directa al sistema y una función de biblioteca que simplifica el trabajo del programador.

---

## Experimento 3: Lectura de archivo usando syscalls

En este experimento se implementó un programa en C que recibe el nombre de un archivo como argumento, lo abre, lee su contenido, lo imprime en pantalla y luego lo cierra.

Además, se agregó manejo de errores para el caso en que el archivo no exista.

### Archivo: `leer_archivo.c`

```c
#include <unistd.h>
#include <sys/syscall.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    char buffer[128];

    if (argc < 2) {
        const char *msg = "Error: debe ingresar el nombre del archivo.\n";
        syscall(SYS_write, 2, msg, 45);
        return 1;
    }

    int fd = syscall(SYS_open, argv[1], O_RDONLY);

    if (fd < 0) {
        const char *msg = "Error: no se pudo abrir el archivo.\n";
        syscall(SYS_write, 2, msg, 37);
        return 1;
    }

    int n = syscall(SYS_read, fd, buffer, sizeof(buffer));

    if (n < 0) {
        const char *msg = "Error: no se pudo leer el archivo.\n";
        syscall(SYS_write, 2, msg, 36);
        syscall(SYS_close, fd);
        return 1;
    }

    syscall(SYS_write, 1, buffer, n);
    syscall(SYS_close, fd);

    return 0;
}
```

### Compilación

```bash
gcc -o leer_archivo leer_archivo.c
```

### Ejecución con archivo existente

```bash
./leer_archivo hola.txt
```

Salida esperada:

```text
Hola mundo
```

### Ejecución con archivo inexistente

```bash
./leer_archivo noexiste.txt
```

Salida esperada:

```text
Error: no se pudo abrir el archivo.
```

### Análisis con strace

```bash
strace ./leer_archivo hola.txt
```

También se usó una versión filtrada para observar solo las syscalls principales:

```bash
strace -e trace=open,openat,read,write,close ./leer_archivo hola.txt
strace -e trace=open,openat,read,write,close ./leer_archivo noexiste.txt
```

### Syscalls principales observadas

Para el caso correcto:

```text
open("hola.txt", O_RDONLY) = 3
read(3, "Hola mundo\n", 128) = 11
write(1, "Hola mundo\n", 11) = 11
close(3) = 0
```

Para el caso de error:

```text
open("noexiste.txt", O_RDONLY) = -1 ENOENT
write(2, "Error: no se pudo abrir el archivo.", 37) = 37
```

### Análisis

- `open`: intenta abrir el archivo indicado por el usuario.
- `read`: lee el contenido del archivo hacia un buffer.
- `write`: imprime el contenido en pantalla o muestra un mensaje de error.
- `close`: libera el descriptor del archivo.
- `ENOENT`: indica que el archivo solicitado no existe.

Este experimento demuestra cómo un programa puede interactuar directamente con archivos usando syscalls y cómo se puede controlar el comportamiento cuando ocurre un error.

---

## Comandos principales usados

```bash
# Experimento 1
echo "Hola mundo" > hola.txt
cat hola.txt
strace cat hola.txt

# Experimento 2
gcc -o hola_syscall hola_syscall.c
./hola_syscall
strace ./hola_syscall

gcc -o hola_printf hola_printf.c
./hola_printf
strace ./hola_printf

strace -e trace=write ./hola_syscall
strace -e trace=write ./hola_printf

# Experimento 3
gcc -o leer_archivo leer_archivo.c
./leer_archivo hola.txt
./leer_archivo noexiste.txt

strace ./leer_archivo hola.txt
strace -e trace=open,openat,read,write,close ./leer_archivo hola.txt
strace -e trace=open,openat,read,write,close ./leer_archivo noexiste.txt
```

---

## Conclusión

El laboratorio permitió observar cómo los programas se comunican con el sistema operativo mediante llamadas al sistema. A través de `strace`, se verificó que operaciones comunes como abrir un archivo, leerlo, imprimir su contenido y cerrarlo requieren syscalls específicas.

También se comprobó que las funciones de biblioteca, como `printf`, facilitan la programación, pero internamente pueden terminar usando llamadas al sistema como `write`.

Finalmente, la implementación de programas en C con syscalls directas permitió comprender con mayor claridad el papel del kernel en la ejecución de operaciones básicas del sistema.