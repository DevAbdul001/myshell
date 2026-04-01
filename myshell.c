#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64

int main()
{
    char input[MAX_INPUT];
    char *args[MAX_ARGS];

    while (1)
    {
        printf("msh> ");
        fflush(stdout);

        if (fgets(input, MAX_INPUT, stdin) == NULL)
        {
            perror("fgets failed");
            continue;
        }

        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0)
        {
            printf("Assalaam Alaykum, see you soon\n");
            break;
        }
        else if (strcmp(input, "hello") == 0)
        {
            printf(" Assalam Alaykum Abdulrahman\n");
            continue;
        }

        char *token = strtok(input, " ");
        int i = 0;

        while (token != NULL && i < MAX_ARGS)
        {
            args[i++] = token;
            token = strtok(NULL, " ");
        }

        args[i] = NULL;

        __pid_t pid = fork();

        if (pid == 0)
        {
            execvp(args[0], args);
            perror("execvp failed");
            exit(1);
        }
        else if (pid > 0)
        {
            int status;
            waitpid(pid, &status, 0);
            printf("Exit status: %d\n", status);
        }
        else
        {
            perror("fork failed");
        }
    }
    return 0;
}