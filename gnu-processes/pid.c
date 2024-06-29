#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <pthread.h>  // For pthread_self()

int main () {
    pid_t pid = getpid();
    pid_t ppid = getppid();
    // Linux: pid_t tid = syscall(SYS_gettid);
    pid_t tid = pthread_self();

    printf("Process ID (PID): %d\n", pid);
    printf("Parent Process ID (PPID): %d\n", ppid);
    printf("Thread ID (TID): %d\n", tid);

    return 0;
}