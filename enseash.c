
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 256

int main(void)
{
    char command[BUFFER_SIZE];
    char character;
    int index;
    pid_t pid;
    ssize_t result;

    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n", 31);
    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n", 28);

    while (1)
    {
        write(STDOUT_FILENO, "enseash % ", 10);

        index = 0;

        while (index < BUFFER_SIZE - 1)
        {
            result = read(STDIN_FILENO, &character, 1);

            if (result <= 0)
            {
                write(STDOUT_FILENO, "\nBye bye...\n", 12);
                return 0;
            }

            if (character == '\n')
                break;

            command[index] = character;
            index++;
        }

        command[index] = '\0';

        if (strncmp(command, "exit", 5) == 0)
        {
            write(STDOUT_FILENO, "Bye bye...\n", 11);
            return 0;
        }

        if (index == 0)
            continue;

        pid = fork();

        if (pid == 0)
        {
            char *arguments[] = {command, NULL};

            execvp(command, arguments);

            write(STDERR_FILENO, "Command not found\n", 18);
            _exit(127);
        }
        else if (pid > 0)
        {
            waitpid(pid, NULL, 0);
        }
        else
        {
            write(STDERR_FILENO, "Fork error\n", 11);
        }
    }

    return 0;
}
