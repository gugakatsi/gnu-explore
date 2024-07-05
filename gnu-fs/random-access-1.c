// 1. Opens a directory stream.
// 2. Reads and prints entries from the directory.
// 3. Saves the position of the directory stream using telldir.
// 4. Reads a few more entries.
// 5. Resets the directory stream to the saved position using seekdir.
// 6. Reads and prints entries from the saved position.
// 7. Rewinds the directory stream to the beginning using rewinddir.
// 8. Reads and prints entries from the beginning again.
// 9. Closes the directory stream.

#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <errno.h>

void list_directory(const char *dirname) {
    DIR *dir;
    struct dirent *entry;
    long int position;
    int count = 0;

    // Open dir stream
    dir = opendir(dirname);
    if (dir == NULL) {
        perror("opendir");
        exit(EXIT_FAILURE);
    }

    // Read and print 
    printf("Initial 3 directory entries:\n");
    while ((entry = readdir(dir)) != NULL && count < 3) {
        printf("  %s\n", entry->d_name);
        count++;
    }

    // Save current position
    position = telldir(dir);

    // Read and print few more entries
    printf("Continuing to read directory entries:\n");
    while ((entry = readdir(dir)) != NULL) {
        printf("  %s\n", entry->d_name);
    }

    // Rewind dir stream to begging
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
