// 1. Create the symbolic link.
// 2. Read the symbolic link to verify its target.
// 3. Resolve the symbolic link to get the canonical path.
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <limits.h>
#include <errno.h>
#include <string.h>

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <target_file> <link_name> <buffer_size>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *target_file = argv[1];
    const char *link_name = argv[2];
    size_t buffer_size = atoi(argv[3]);
    char *buffer = malloc(buffer_size);
    if (!buffer) {
        handle_error("malloc");
    }

    // Create a symb link
    if (symlink(target_file, link_name) == -1) {
        handle_error("symlink");
    }
    printf("Created symbolic link: %s -> %s\n", link_name, target_file);

    // Read a symb link
    ssize_t len = readlink(link_name, buffer, buffer_size);
    if (len == -1) {
        handle_error("readlink");
    }
    buffer[len] = '\0';
    printf("Symbolic link %s points to: %s\n", link_name, buffer);

    // Resolve the symbolic link to get the canonical path
    char resolved_path[PATH_MAX];
    if (!realpath(link_name, resolved_path)) {
        handle_error("realpath");
    }
    printf("Canonical path of %s: %s\n", link_name, resolved_path);

    free(buffer);

    return 0;
}