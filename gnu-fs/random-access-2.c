#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <errno.h>
#include <stddef.h>

void list_directory(const char *dirname) {
    DIR *dir;
    struct dirent *entry;
    long int position;
    int count = 0;

    // Open the directory stream
    dir = opendir(dirname);
    if (dir == NULL) {
        perror("opendir");
        exit(EXIT_FAILURE);
    }

    // Read and print entries from the directory
    printf("Initial directory entries:\n");
    while ((entry = readdir(dir)) != NULL && count < 3) {
        printf("  %s\n", entry->d_name);
        count++;
    }

    // Save the current position
    position = telldir(dir);

    // Read and print a few more entries
    printf("Continuing to read directory entries:\n");
    while ((entry = readdir(dir)) != NULL) {
        printf("  %s\n", entry->d_name);
    }

    // Reset to the saved position
    seekdir(dir, position);
    
    // Read and print entries from the saved position
    printf("Directory entries from saved position:\n");
    while ((entry = readdir(dir)) != NULL) {
        printf("  %s\n", entry->d_name);
    }

    // Rewind the directory stream to the beginning
    rewinddir(dir);

    // Read and print entries from the beginning again
    printf("Directory entries after rewind:\n");
    while ((entry = readdir(dir)) != NULL) {
        printf("  %s\n", entry->d_name);
    }

    // Close the directory stream
    if (closedir(dir) == -1) {
        perror("closedir");
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory_path>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    list_directory(argv[1]);
    return 0;
}
