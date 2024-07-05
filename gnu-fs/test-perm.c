#include <stdio.h>
#include <unistd.h>
#include <errno.h>

void check_access(const char *filename) {
    if (access(filename, R_OK) == 0) {
        printf("Read access is permitted for %s\n", filename);
    } else {
        if (errno == EACCES) {
            printf("Read access is denied for %s\n", filename);
        } else if (errno == ENOENT) {
            printf("File %s does not exist\n", filename);
        } else if (errno == EROFS) {
            printf("File %s is on a read-only file system\n", filename);
        } else {
            perror("access");
        }
    }

    if (access(filename, W_OK) == 0) {
        printf("Write access is permitted for %s\n", filename);
    } else {
        if (errno == EACCES) {
            printf("Write access is denied for %s\n", filename);
        } else if (errno == ENOENT) {
            printf("File %s does not exist\n", filename);
        } else if (errno == EROFS) {
            printf("File %s is on a read-only file system\n", filename);
        } else {
            perror("access");
        }
    }
}

int main() {
    const char *filename = "example.txt";
    check_access(filename);
    return 0;
}
