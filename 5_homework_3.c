#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int rc = fork();
    if (rc < 0) {
        fprintf(stderr, "fork failed\n");
        return 1;
    } else if (rc == 0) {
        printf("hello\n");
    } else {
        wait(NULL); // ensure child prints first
        printf("goodbye\n");
    }
    return 0;
}
