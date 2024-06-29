#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main() {
    int filedes[2];
    pid_t pid;
    char buffer[100];

    // Create a pipe
    if (pipe(filedes) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    // Fork a child process
    pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {  // Child process
        close(filedes[1]);  // Close unused write end
        read(filedes[0], buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);
        close(filedes[0]);  // Close read end
    } else {  // Parent process
        close(filedes[0]);  // Close unused read end
        const char *msg = "Hello from parent";
        write(filedes[1], msg, strlen(msg) + 1);
        close(filedes[1]);  // Close write end
        wait(NULL);  // Wait for child process to finish
    }

    return 0;
}
