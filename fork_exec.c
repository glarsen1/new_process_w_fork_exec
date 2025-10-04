#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main()
{
    pid_t pid, pidw;
    int status;

    printf("\nExample of fork() + exec() functions\n");
    pid = fork();

    if (pid == -1)
    {
        perror("fork() Error");
        exit(EXIT_FAILURE);
    }
    else if (pid == 0)
    {
        printf("Child code: Replace process image with the ls command and execute!\n");

        if (execl("/bin/ls", "ls", "-al", NULL) == -1)
        {
            perror("execl has failed");
            exit(EXIT_FAILURE);
        }
    }
    else
    {
        printf("Parent Code: PID = %d PPID = %d\n", (int)getpid(), (int)getppid());
        printf("Parent Code: Initiate wait()\n");

        pidw = wait(&status);

        if (pidw == -1)  // ✅ fixed bug here
        {
            perror("wait() has failed");
        }
        else
        {
            if (WIFEXITED(status))
            {
                printf("Child (pid = %d) has finished with code %d\n", (int)pidw, WEXITSTATUS(status));
            }
            else if (WIFSIGNALED(status))
            {
                printf("Child (pid = %d) has finished by signal %d\n", (int)pidw, WTERMSIG(status));
            }
        }
    }

    printf("Parent Code: Child process finished, program ending!\n");

    return 0;
}
