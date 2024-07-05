#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <existing_file> <new_link_path>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *existing_file = argv[1];
    const char *new_link_path = argv[2];
    int flags = AT_SYMLINK_FOLLOW; // Follow symbolic links

    // Create a hard link using linkat
    if (linkat(AT_FDCWD, existing_file, AT_FDCWD, new_link_path, flags) == -1) {
        perror("linkat");
        exit(EXIT_FAILURE);
    }

    printf("Created hard link from %s to %s\n", existing_file, new_link_path);

    return 0;
}
