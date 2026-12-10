
#include <unistd.h>

int main(void)
{
    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n", 31);
    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n", 28);
    write(STDOUT_FILENO, "enseash % ", 10);

    return 0;
}
