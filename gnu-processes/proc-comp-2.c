#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <signal.h>

void notice_termination(int pid, int status) {
    if (WIFEXITED(status)) {
        printf("Child %d exited with status %d\n", pid, WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("Child %d killed by signal %d\n", pid, WTERMSIG(status));
    }
}

void sigchld_handler(int signum) {
    int pid, status, serrno;
    serrno = errno;

    while (1) {
        pid = waitpid(WAIT_ANY, &status, WNOHANG);
        if (pid < 0) {
            if (errno = ECHILD) {
                break; // no more child proc
            }
            perror("waitpid");
            break;
        }
        if (pid == 0) {
            break; // No child proc has changed state
        }
        notice_termination(pid, status);
    }

    errno = serrno;
}

int main() {
    struct sigaction sa;
    sa.sa_handler = sigchld_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;

    if (sigaction(SIGCHLD, &sa, NULL) == -1) {
        perror("sigaction");
        exit(1);
    }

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
        // Parent process
        printf("Parent process (PID: %d)\n", getpid());
        // Wait for child process to terminate
        pause();
    }

    return 0;
}