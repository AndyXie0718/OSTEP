#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
int main(int argc, char *argv[])
{
    printf("hello world(pid:%d)\n", (int)getpid());
    int rc = fork();
    // fork() 之后父子进程都会从 fork() 返回处继续执行，所以它们都会继承并执行同一段代码：
    // 先打印 “hello world...”，然后子进程打印 “child”，父进程打印 “parent”。因此输出三行
    if (rc < 0)
    {
        //fork failed; exit
        fprintf(stderr,"fork failed\n");
        exit(1);
    } 
    else if (rc == 0)  // child (new process)
        printf("hello, I am child (pid:%d)\n",(int)getpid());
    else
    {
        // parent goes down this path (main)
        int wc = wait(NULL);    // 如果不添加wait, 那么输出结果打印顺序可能子进程先于父进程也有可能反过来
        printf("hello, I am parent of %d (wc:%d)(pid:%d)\n", rc, wc, (int) getpid());
    }
    return 0;
}

// gcc 5_3.c -o 5_3
//  ./5_3

// hello world(pid:3203)
// hello,I am child (pid:3204)
// hello, I am parent of 3204 (wc:3204)(pid:3203)
