#include <stdio.h>
#include <unistd.h>

int main() {
    int x = 100;
    int rc = fork();
    if (rc < 0) {
        fprintf(stderr, "fork failed\n");
        return 1;
    } else if (rc == 0) {
        // child process
        printf("Child: x = %d\n", x);
        x = 200;
        printf("Child changed x to %d\n", x);
    } else {
        // parent process
        printf("Parent: x = %d\n", x);
        x = 300;
        printf("Parent changed x to %d\n", x);
    }
    return 0;
}
