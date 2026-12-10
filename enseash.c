
#define _POSIX_C_SOURCE 200809L

#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

#define BUFFER_SIZE 256
#define PROMPT_SIZE 10

/* Display a positive integer */
void displayNumber(long long number)
{
    char buffer[20];
    int index = 0;

    if (number == 0)
    {
        write(STDOUT_FILENO, "0", 1);
        return;
    }

    while (number > 0)
    {
        buffer[index] = '0' + (number % 10);
        number = number / 10;
        index++;
    }

    while (index > 0)
    {
        index--;
        write(STDOUT_FILENO, &buffer[index], 1);
    }
}

/* Calculate the execution time in milliseconds */
long long calculateTime(struct timespec start, struct timespec end)
{
    long long seconds;
    long long nanoseconds;

    seconds = end.tv_sec - start.tv_sec;
    nanoseconds = end.tv_nsec - start.tv_nsec;

    return seconds * 1000 + nanoseconds / 1000000;
}

/* Display the result and execution time */
void displayStatus(int status, long long elapsedTime)
{
    if (WIFEXITED(status))
    {
        write(STDOUT_FILENO, "enseash [exit:", 14);
        displayNumber(WEXITSTATUS(status));
    }
    else if (WIFSIGNALED(status))
    {
        write(STDOUT_FILENO, "enseash [sign:", 14);
        displayNumber(WTERMSIG(status));
    }
    else
    {
        write(STDOUT_FILENO, "enseash", 7);
    }

    write(STDOUT_FILENO, "|", 1);
    displayNumber(elapsedTime);
    write(STDOUT_FILENO, "ms] % ", 6);
}

/* Read a command from the keyboard */
int readCommand(char *command)
{
    char character;
    int index = 0;
    ssize_t result;

    while (index < BUFFER_SIZE - 1)
    {
        result = read(STDIN_FILENO, &character, 1);

        if (result == 0)
            return 0;

        if (result < 0)
            return -1;

        if (character == '\n')
            break;

        command[index] = character;
        index++;
    }

    command[index] = '\0';

    return 1;
}

/* Execute a command and measure its execution time */
int executeCommand(char *command, int *status, long long *elapsedTime)
{
    pid_t pid;
    struct timespec start;
    struct timespec end;

    if (clock_gettime(CLOCK_MONOTONIC, &start) == -1)
    {
        write(STDERR_FILENO, "Clock error\n", 12);
        return -1;
    }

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
        if (waitpid(pid, status, 0) == -1)
        {
            write(STDERR_FILENO, "Wait error\n", 11);
            return -1;
        }

        if (clock_gettime(CLOCK_MONOTONIC, &end) == -1)
        {
            write(STDERR_FILENO, "Clock error\n", 12);
            return -1;
        }

        *elapsedTime = calculateTime(start, end);

        return 0;
    }
    else
    {
        write(STDERR_FILENO, "Fork error\n", 11);
        return -1;
    }
}

int main(void)
{
    char command[BUFFER_SIZE];
    int status = 0;
    int hasStatus = 0;
    int result;
    long long elapsedTime = 0;

    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n", 31);
    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n", 28);

    while (1)
    {
        if (hasStatus)
            displayStatus(status, elapsedTime);
        else
            write(STDOUT_FILENO, "enseash % ", PROMPT_SIZE);

        result = readCommand(command);

        if (result == 0)
        {
            write(STDOUT_FILENO, "\nBye bye...\n", 12);
            return 0;
        }

        if (result == -1)
        {
            write(STDERR_FILENO, "Read error\n", 11);
            return 1;
        }

        if (strncmp(command, "exit", 5) == 0)
        {
            write(STDOUT_FILENO, "Bye bye...\n", 11);
            return 0;
        }

        if (command[0] == '\0')
            continue;

        if (executeCommand(command, &status, &elapsedTime) == 0)
            hasStatus = 1;
    }

    return 0;
}
