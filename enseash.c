
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 256

void write_number(int number)
{
    char buffer[12];
    int index = 0;

    if (number == 0)
    {
        write(STDOUT_FILENO, "0", 1);
        return;
    }

    while (number > 0)
    {
        buffer[index] = '0' + number % 10;
        number = number / 10;
        index++;
    }

    while (index > 0)
    {
        index--;
        write(STDOUT_FILENO, &buffer[index], 1);
    }
}

int main(void)
{
    char command[BUFFER_SIZE];
    char character;
    int index;
    int status;
    int has_status = 0;
    pid_t pid;

    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n", 31);
    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n", 28);

    while (1)
    {
        if (has_status)
        {
            if (WIFEXITED(status))
            {
                write(STDOUT_FILENO, "enseash [exit:", 14);
                write_number(WEXITSTATUS(status));
            }
            else if (WIFSIGNALED(status))
            {
                write(STDOUT_FILENO, "enseash [sign:", 14);
                write_number(WTERMSIG(status));
            }

            write(STDOUT_FILENO, "] % ", 4);
        }
        else
        {
            write(STDOUT_FILENO, "enseash % ", 10);
        }

        index = 0;

        while (index < BUFFER_SIZE - 1)
        {
            if (read(STDIN_FILENO, &character, 1) <= 0)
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
            waitpid(pid, &status, 0);
            has_status = 1;
        }
        else
        {
            write(STDERR_FILENO, "Fork error\n", 11);
        }
    }

    return 0;
}
