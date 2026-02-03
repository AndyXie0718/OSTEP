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
        // child process
        printf("Child: execl()\n");
        execl("/bin/ls", "ls", NULL);
        printf("Child: execle()\n");
        // execle requires envp, skipping for brevity
        printf("Child: execlp()\n");
        execlp("ls", "ls", NULL);
        printf("Child: execv()\n");
        char *args[] = {"ls", NULL};
        execv("/bin/ls", args);
        printf("Child: execvp()\n");
        execvp("ls", args);
        // execvP is not POSIX standard, skipping
        printf("If you see this, exec failed\n");
    } else {
        wait(NULL);
    }
    return 0;
}
