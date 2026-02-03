#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int pipefd[2];
    pipe(pipefd);
    int rc1 = fork();
    if (rc1 == 0) {
        // first child: write to pipe
        close(pipefd[0]); // close read end
        dup2(pipefd[1], STDOUT_FILENO);
        printf("hello from child 1\n");
        close(pipefd[1]);
        exit(0);
    }
    int rc2 = fork();
    if (rc2 == 0) {
        // second child: read from pipe
        close(pipefd[1]); // close write end
        dup2(pipefd[0], STDIN_FILENO);
        char buf[100];
        fgets(buf, sizeof(buf), stdin);
        printf("child 2 read: %s", buf);
        close(pipefd[0]);
        exit(0);
    }
    close(pipefd[0]);
    close(pipefd[1]);
    wait(NULL);
    wait(NULL);
    return 0;
}
