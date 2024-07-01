#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main() {
    char *initial_dir = getcwd(NULL, 0);
    if (initial_dir == NULL) {
        perror("getcwd");
        return EXIT_FAILURE;
    }

    printf("Initial working directory: %s\n", initial_dir);
    free(initial_dir);

    const char *new_dir = "./testdir";
    if (chdir(new_dir) == -1) {
        perror("chdir");
        return EXIT_FAILURE;
    }

    char *current_dir = getcwd(NULL, 0);
    if (current_dir == NULL) {
        perror("getcwd");
        return EXIT_FAILURE;
    }

    printf("New working directory: %s\n", current_dir);
    free(current_dir);

    return EXIT_SUCCESS;
}
