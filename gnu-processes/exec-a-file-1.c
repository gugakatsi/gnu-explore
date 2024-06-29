#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    char *args[] = {"ls", "-l", NULL}; // Command and arguments
    execvp("ls", args); // Execute ls command, searches PATH for executable

    // If execvp returns, it indicates an error
    perror("execvp");
    return 1;
}
