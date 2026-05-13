#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    pid_t pid;

    printf("Parent Process Started\n");

    pid = fork();

    if(pid < 0)
    {
        // Fork failed
        printf("Process creation failed\n");
    }
    else if(pid == 0)
    {
        // Child Process
        printf("Child Process Running\n");
        printf("Child PID  : %d\n", getpid());
        printf("Parent PID : %d\n", getppid());

        // Replace child process with ls command
        execl("/bin/ls", "ls", "-l", NULL);

        // This executes only if exec fails
        printf("exec failed\n");
    }
    else
    {
        // Parent Process
        printf("Parent Process Running\n");
        printf("Parent PID : %d\n", getpid());

        // Wait for child to finish
        wait(NULL);

        printf("Child process completed\n");
    }

    return 0;
}