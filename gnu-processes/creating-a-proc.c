#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>   // For vfork(), getpid(), getppid()
#include <sys/wait.h> // For wait()

int main() {
    pid_t pid = vfork();

    if (pid == -1) {
        // vfork failed
        perror("vfork");
        return 1;
    } else if (pid == 0) {
        // Child process
        printf("Child process: PID=%d, PPID=%d\n", getpid(), getppid());
        // Child-specific actions here
        _exit(0); // Exit the child process
    } else {
        // Parent process
        printf("Parent process: PID=%d, Child PID=%d\n", getpid(), pid);
        // Parent-specific actions here
        wait(NULL); // Wait for child to finish
    }

    return 0;
}
