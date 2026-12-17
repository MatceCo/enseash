
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

#define BUFFER_SIZE 256
#define MAX_ARGUMENTS 64

#define WELCOME_MESSAGE "Bienvenue dans le Shell ENSEA.\n"
#define EXIT_MESSAGE "Pour quitter, tapez 'exit'.\n"
#define GOODBYE_MESSAGE "Bye bye...\n"
void recognition_pipe()
{
    write(STDOUT_FILENO, "Pipe détécté",1):
    
}
void write_number(long number)
{
    char digits[20];
    int i = 0;
    if (number == 0)
    {
        write(STDOUT_FILENO, "0", 1);
        return;
    }

    while (number > 0)
    {
        digits[i++] = '0' + number % 10;
        number /= 10;
    }
    while (i > 0)
        write(STDOUT_FILENO, &digits[--i], 1);
}
void display_prompt(int has_status, int status, long elapsed_ms)
{
    if (!has_status)
    {
        write(STDOUT_FILENO, "enseash % ", 10);
        return;
    }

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
    else
    {
        write(STDOUT_FILENO, "enseash % ", 10);
        return;
    }
    
    write(STDOUT_FILENO, "|", 1);
    write_number(elapsed_ms);
    write(STDOUT_FILENO, "ms] % ", 6);
}

int main(void)
{
    char command[BUFFER_SIZE];
    char *args[MAX_ARGUMENTS];
    char *input_file;
    char *output_file;
    char *token;
    ssize_t bytes_read;
    pid_t pid;
    int status = 0;
    int has_status = 0;
    int argument_count;
    int fd;
    int i;

    struct timespec start_time;
    struct timespec end_time;
    long elapsed_ms = 0;

    write(STDOUT_FILENO, WELCOME_MESSAGE, sizeof(WELCOME_MESSAGE) - 1);
    write(STDOUT_FILENO, EXIT_MESSAGE, sizeof(EXIT_MESSAGE) - 1);

    while (1)
    {
        display_prompt(has_status, status, elapsed_ms);

        bytes_read = read(STDIN_FILENO, command, BUFFER_SIZE - 1);

        if (bytes_read <= 0)
        {
            if (bytes_read == 0)
                write(STDOUT_FILENO, "\n", 1);
            break;
        }

        command[bytes_read] = '\0';
        command[strcspn(command, "\n")] = '\0';

        if (strcmp(command, "exit") == 0)
            break;

        input_file = NULL;
        output_file = NULL;
        argument_count = 0;

        token = strtok(command, " \t");

        while (token != NULL && argument_count < MAX_ARGUMENTS - 1)
        {
            if (strcmp(token, "<") == 0)
            {
                token = strtok(NULL, " \t");

                if (token == NULL)
                    break;

                input_file = token;
            }
            else if (strcmp(token, ">") == 0)
            {
                token = strtok(NULL, " \t");

                if (token == NULL)
                    break;

                output_file = token;
            }
            else
            {
                args[argument_count++] = token;
            }

            token = strtok(NULL, " \t");
        }

        args[argument_count] = NULL;

        if (argument_count == 0)
            continue;

        clock_gettime(CLOCK_MONOTONIC, &start_time);

        pid = fork();

        if (pid < 0)
        {
            write(STDERR_FILENO, "Erreur de ce neuill de fork\n", 11);
            continue;
        }

        if (pid == 0)
        {
            if (input_file != NULL)
            {
                fd = open(input_file, O_RDONLY);

                if (fd < 0)
                {
                    write(STDERR_FILENO, "Input file error\n", 17);
                    _exit(EXIT_FAILURE);
                }

                dup2(fd, STDIN_FILENO);
                close(fd);
            }

            if (output_file != NULL)
            {
                fd = open(output_file,
                          O_WRONLY | O_CREAT | O_TRUNC, 0644);

                if (fd < 0)
                {
                    write(STDERR_FILENO, "Output file error\n", 18);
                    _exit(EXIT_FAILURE);
                }

                dup2(fd, STDOUT_FILENO);
                close(fd);
            }

            execvp(args[0], args);

            write(STDERR_FILENO, "Command not found\n", 18);
            _exit(EXIT_FAILURE);
        }

        if (waitpid(pid, &status, 0) < 0)
        {
            write(STDERR_FILENO, "Wait error\n", 11);
            continue;
        }
        clock_gettime(CLOCK_MONOTONIC, &end_time);

        elapsed_ms =
            (end_time.tv_sec - start_time.tv_sec) * 1000 +
            (end_time.tv_nsec - start_time.tv_nsec) / 1000000;

        has_status = 1;
    }

    write(STDOUT_FILENO, GOODBYE_MESSAGE, sizeof(GOODBYE_MESSAGE) - 1);
    return 0;
}