#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>

void create_fifo(const char *path) {
    mode_t mode = 0666; // Read write permissions for everyone

    if (mkfifo(path, mode) == -1) {
        if (errno != EEXIST) {
            perror("mkfifo");
            exit(EXIT_FAILURE);
        }
    }

    printf("> FIFO created at path: %s\n", path);
}

void write_to_fifo(const char *path) {
    int fd = open(path, O_WRONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    const char* message = "Hello from writer process..";
    ssize_t num_written = write(fd, message, strlen(message));
    if (num_written == -1) {
        perror("write");
        close(fd);
        exit(EXIT_FAILURE);
    }

    close(fd);
    printf("> Message written to FIFO\n");
}

void read_from_fifo(const char *path) {
    int fd = open(path, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    char buffer[128];
    ssize_t num_read = read(fd, buffer, sizeof(buffer) - 1);
    if (num_read == -1) {
        perror("read");
        close(fd);
        exit(EXIT_FAILURE);
    }
    buffer[num_read] = '\0'; // Ensure null-termination after reading data
    
    printf("> Message read from FIFO: %s\n", buffer);
    close(fd);
}

int main() {
    const char *fifo_path = "/tmp/my_fifo";

    create_fifo(fifo_path);

    // Fork a child process to demonstrate communication
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // Child process (reader)
        printf("Child process (reader) opening FIFO...\n");
        read_from_fifo(fifo_path);
    } else {
        // Parent process (writer)
        printf("Parent process (writer) opening FIFO...\n");
        write_to_fifo(fifo_path);
    }

    return 0;
}
