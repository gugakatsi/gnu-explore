#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

// When you run the fork_example program, you see output from both the parent and the child process. 
// This is expected behavior because fork creates a new process (the child), 
// and both the parent and the child processes continue executing from the point where fork was called
int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        return 1;
    } else if (pid == 0) {
        printf("This is the child process. %d\n", pid);
    } else {
        printf("This is the parent process. Child PID: %d\n", pid);
    }

    return 0;
}
