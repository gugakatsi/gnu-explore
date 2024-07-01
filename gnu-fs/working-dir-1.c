#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>

char* gnu_getcwd() {
    size_t size = 100;
    char *buffer;

    while (1) {
        buffer = (char *) malloc(size);
        if (buffer == NULL) {
            perror("malloc");
            return NULL;
        }

        if (getcwd(buffer, size) == buffer) {
            return buffer;
        }

        free(buffer);
        if (errno != ERANGE) {
            perror("getcwd");
            return NULL;
        }

        size *= 2;
    }
}

int main() {
    char *cwd = gnu_getcwd();
    if (cwd != NULL) {
        printf("Current working directory: %s\n", cwd);
        free(cwd);
    } else {
        printf("Failed to get current working directory\n");
    }

    return 0;
}
