#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <signal.h>

// Using wait4 to Get Resource Usage
int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child process
        printf("Child process (PID: %d)\n", getpid());
        sleep(2);  // Simulate some work
        exit(0);
    } else {
        // Parent proc
        int status;
        struct rusage usage;
        pid_t child_pid = wait4(pid, &status, 0, &usage);

        if (child_pid == -1) {
            perror("wait4 failed");
            exit(1);
        }

        if (WIFEXITED(status)) {
            printf("Child (PID: %d) exited with status %d\n", child_pid, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child (PID: %d) was killed by signal %d\n", child_pid, WTERMSIG(status));
        }
        
        printf("User CPU time used: %ld.%06ld sec\n", usage.ru_utime.tv_sec, usage.ru_utime.tv_usec);
        printf("System CPU time used: %ld.%06ld sec\n", usage.ru_stime.tv_sec, usage.ru_stime.tv_usec);
    }

    return 0;
}