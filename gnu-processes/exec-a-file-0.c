#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    char* args[] = { "ls", "-l", NULL };
    execv("/bin/ls", args);
    // if execv returns -> means error
    perror("execv");
    return 1;
}