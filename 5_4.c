// [C语言: strdup函数的使用](https://blog.csdn.net/weixin_44498318/article/details/116082649)
// [strdup: 字符串拷贝库函数](https://www.cnblogs.com/dylancao/p/10677660.html)

// 使用示例(功能类似strcpy, 但是无需输入字符长度, 也无需提前malloc分配内存(该函数内置),
// 仅需搭配free()释放内存)
// #include <string.h>
// newstr() = strdup(char[] str); free(new_str);

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
    printf("hello world (pid:%d)\n", (int)getpid());
    int rc = fork();
    if (rc < 0)
    {
        // fork failed; exit
        fprintf(stderr, "fork failed\n");
        exit(1);
    }
    else if (rc == 0)
    {
        // child (new process)
        printf("hello, I am child (pid:%d)\n", (int)getpid());
        char *myargs[3];
        myargs[0] = strdup("wc");   // program: "wc" (word count) linux系统内置计数程序??
        myargs[1] = strdup("5_3.c"); // argument: file to count 被计数的文件名
        myargs[2] = NULL;            // marks end of array
        
        // execvp函数定义在 unist.h 头文件
        // execvp不创建新进程，而是直接将当前
        // 运行的程序替换为传入参数对应的运行程序. 在 exec()之后代码段不会返回
        execvp(myargs[0], myargs);   // 相当于在bash输入 "wc 5_3.c", 会有对应输出
        // 输出(33：行数; 112：单词数（空白分隔的词）; 1107：字节数; 5_3.c：文件名)
        // hello world (pid:69462)
        // hello, I am child (pid:69463)
        //   33  112 1107 5_3.c
        // hello, I am parent of 69463 (wc:69463) (pid:69462)
        printf("this shouldn't print out");
    }
    else
    {
        // parent goes down this path (main)
        int wc = wait(NULL);
        printf("hello, I am parent of %d (wc:%d) (pid:%d)\n",
               rc, wc, (int)getpid());
    }
    return 0;
}
