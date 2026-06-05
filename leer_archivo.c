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
