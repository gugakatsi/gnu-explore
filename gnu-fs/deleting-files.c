#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <limits.h>
#include <errno.h>
#include <string.h>
#include <fcntl.h>

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void create_file(const char *filename) {
    int fd = open(filename, O_WRONLY | O_CREAT, 0644);
    if (fd == -1) {
        handle_error("open");
    }
    write(fd, "Sample content\n", 15);
    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc < 4 || argc > 5) {
        fprintf(stderr, "Usage: %s <target_file> <link_name> <buffer_size> [<create_regular_file>]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *target_file = argv[1];
    const char *link_name = argv[2];
    size_t buffer_size = atoi(argv[3]);
    char *buffer = malloc(buffer_size);
    if (!buffer) {
        handle_error("malloc");
    }

    // Optionally create a regular file
    if (argc == 5 && strcmp(argv[4], "true") == 0) {
        create_file(target_file);
        printf("Created regular file: %s\n", target_file);
    }

    // Create the symbolic link
    if (symlink(target_file, link_name) == -1) {
        handle_error("symlink");
    }
    printf("Created symbolic link: %s -> %s\n", link_name, target_file);

    // Read the symbolic link
    ssize_t len = readlink(link_name, buffer, buffer_size);
    if (len == -1) {
        handle_error("readlink");
    }
    buffer[len] = '\0'; // Null-terminate the buffer
    printf("Symbolic link %s points to: %s\n", link_name, buffer);

    // Resolve the symbolic link to get the canonical path
    char resolved_path[PATH_MAX];
    if (!realpath(link_name, resolved_path)) {
        handle_error("realpath");
    }
    printf("Canonical path of %s: %s\n", link_name, resolved_path);

    // Delete the symbolic link
    if (unlink(link_name) == -1) {
        handle_error("unlink (symbolic link)");
    }
    printf("Deleted symbolic link: %s\n", link_name);

    // Optionally delete the regular file
    if (argc == 5 && strcmp(argv[4], "true") == 0) {
        if (unlink(target_file) == -1) {
            handle_error("unlink (regular file)");
        }
        printf("Deleted regular file: %s\n", target_file);
    }

    free(buffer);
    return 0;
}
