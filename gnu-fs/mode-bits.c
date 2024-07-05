#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

void print_permissions(mode_t mode) {
    printf("User: %c%c%c\n",
           (mode & 0400) ? 'r' : '-',
           (mode & 0200) ? 'w' : '-',
           (mode & 0100) ? 'x' : '-');
    printf("Group: %c%c%c\n",
           (mode & 0040) ? 'r' : '-',
           (mode & 0020) ? 'w' : '-',
           (mode & 0010) ? 'x' : '-');
    printf("Others: %c%c%c\n",
           (mode & 0004) ? 'r' : '-',
           (mode & 0002) ? 'w' : '-',
           (mode & 0001) ? 'x' : '-');
}

void change_permissions(const char *filename, mode_t mode) {
    if (chmod(filename, mode) == 0) {
        printf("Successfully changed permissions of %s\n", filename);
    } else {
        perror("chmod");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *filename = argv[1];
    struct stat file_stat;

    // Get current file permissions
    if (stat(filename, &file_stat) == 0) {
        printf("Current permissions of %s:\n", filename);
        print_permissions(file_stat.st_mode);
    } else {
        perror("stat");
        exit(EXIT_FAILURE);
    }

    // Change file permissions
    mode_t new_mode = 0400 | 0200 | 0040 | 0004; // Equivalent to S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH
    change_permissions(filename, new_mode);

    // Verify new file permissions
    if (stat(filename, &file_stat) == 0) {
        printf("New permissions of %s:\n", filename);
        print_permissions(file_stat.st_mode);
    } else {
        perror("stat");
        exit(EXIT_FAILURE);
    }

    return 0;
}
