#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

// This example shows how to use waitpid with 
// the WNOHANG option to avoid blocking if no child process has terminated.
int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    } else if (pid == 0) {
        printf("Child process (PID: %d)\n", getpid());
        sleep(2);  // Simulate some work
        exit(0);
    } else {
        int status;
        pid_t child_pid;

        do {
            child_pid = waitpid(pid, &status, WNOHANG);
            if (child_pid == 0) {
                printf("No child proc has exited yet\n");
                sleep(1); // Wait bit before check again
            }
        } while (child_pid == 0);

        if (child_pid == -1) {
            perror("waitpid failed");
            exit(1);
        }

        if (WIFEXITED(status)) {
            printf("Child (PID: %d) exited with status %d\n", child_pid, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child (PID: %d) was killed by signal %d\n", child_pid, WTERMSIG(status));
        }
    }

    return 0;
}