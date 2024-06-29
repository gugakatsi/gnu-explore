#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child process
        printf("Child process (PID: %d)\n", getpid());
        // Uncomment one of the following lines to test different termination scenarios
        // exit(0);           // Normal exit
        // exit(1);           // Exit with error
        // raise(SIGTERM);    // Termination by signal
        // abort();           // Generate a core dump
        sleep(2);           // Simulate some work
        exit(0);            // Normal exit
    } else {
        // Parent process
        int status;
        pid_t child_pid = wait(&status);

        if (child_pid == -1) {
            perror("wait failed");
            exit(1);
        }
        
        if (WIFEXITED(status)) {
            printf("Child (PID: %d) exited with status %d\n", child_pid, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child (PID: %d) was killed by signal %d\n", child_pid, WTERMSIG(status));
            if (WCOREDUMP(status)) {
                printf("Child (PID: %d) produced a core dump\n", child_pid);
            }
        } else if (WIFSTOPPED(status)) {
            printf("Child (PID: %d) was stopped by signal %d\n", child_pid, WSTOPSIG(status));
        }
    }

    return 0;
}
