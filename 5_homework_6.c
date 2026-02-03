#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int rc = fork();
    if (rc < 0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if (rc == 0) {
        printf("Child process\n");
    } else {
        int status;
        int ret = waitpid(rc, &status, 0);
        printf("Parent: waitpid() returned %d\n", ret);
    }
    return 0;
}
