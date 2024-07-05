// 1. Create a new directory.
// 2. Check if the directory was created successfully.
// 3. Handle potential errors.
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    const char *dirname = "example_directory";
    mode_t mode = 0755;  // rwxr-xr-x

    // Step 1: Create a new directory
    if (mkdir(dirname, mode) == -1) {
        handle_error("mkdir");
    }
    printf("Created directory: %s\n", dirname);

    // Step 2: Check if the directory was created successfully
    if (access(dirname, F_OK) == 0) {
        printf("Directory %s exists.\n", dirname);
    } else {
        handle_error("access");
    }

    // Step 3: Clean up: Remove the directory
    if (rmdir(dirname) == -1) {
        handle_error("rmdir");
    }
    printf("Deleted directory: %s\n", dirname);

    return 0;
}
