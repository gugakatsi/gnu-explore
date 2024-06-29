#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child proc
        printf("Child process with PID: %d\n", getpid());
        sleep(2); // Simulate some work
        exit(0);
    } else {
        // Parent proc
        int status;
        pid_t child_pid = wait(&status);

        if (child_pid == -1) {
            perror("wait failed");
            exit(1);
        }

        if (WIFEXITED(status)) {
            printf("Child with PID: %d, exitted with status %d\n", child_pid, WEXITSTATUS(status)); 
        } else if (WIFSIGNALED(status)) {
            printf("Child (PID: %d) was killed by signal %d\n", child_pid, WTERMSIG(status));
        }
    }

    return 0;
}