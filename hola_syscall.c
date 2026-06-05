#include <unistd.h>
#include <sys/syscall.h>

int main() {
    const char *msg = "Hola desde syscall!\n";
    syscall(SYS_write, 1, msg, 20); // 1 = STDOUT
    return 0;
}
