#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>

#define FIFO_PATH "/Users/gugakatsiashvili/my_fifo"
#define BUFFER_SIZE 128

// Global variable for FIFO file descriptor
int fifo_fd;

// Function to create FIFO
void create_fifo(const char *path) {
    mode_t mode = 0666; // Read write perm for everyone

    if (mkfifo(path, mode) == -1) {
        if (errno != EEXIST) {
            perror("mkfifo");
            exit(EXIT_FAILURE);
        }
    }

    printf("> FIFO was created at path %s.\n", path);
}

// Thread function for writing to FIFO
void *write_to_fifo(void *arg) {
    const char *message = "Hello from writer thread";
    ssize_t num_written = write(fifo_fd, message, strlen(message));
    if (num_written == -1) {
        perror("write");
        close(fifo_fd);
        exit(EXIT_FAILURE);
    }

    printf("> Message written to FIFO by writer thread\n");

    pthread_exit(NULL);
}

// Thread function for reading from FIFO
void *read_from_fifo(void *arg) {
    char buffer[BUFFER_SIZE];
    ssize_t num_read = read(fifo_fd, buffer, BUFFER_SIZE - 1);
    if (num_read == -1) {
        perror("read");
        close(fifo_fd);
        exit(EXIT_FAILURE);
    }
    buffer[num_read] = '\0'; // Ensure null-termination after reading data

    printf("> Message read from FIFO by reader thread: %s\n", buffer);

    pthread_exit(NULL);
}

int main() {
    create_fifo(FIFO_PATH);

    // Open FIFO for both reading and writing in non-blocking mode
    fifo_fd = open(FIFO_PATH, O_RDWR | O_NONBLOCK);
    if (fifo_fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Initialize thread identifiers
    pthread_t writer_thread, reader_thread;
    int ret;

    // Create writer thread
    ret = pthread_create(&writer_thread, NULL, write_to_fifo, NULL);
    if (ret != 0) {
        fprintf(stderr, "Error creating writer thread: %s\n", strerror(ret));
        exit(EXIT_FAILURE);
    }

    // Create reader thread
    ret = pthread_create(&reader_thread, NULL, read_from_fifo, NULL);
    if (ret != 0) {
        fprintf(stderr, "Error creating reader thread: %s\n", strerror(ret));
        exit(EXIT_FAILURE);
    }

    // Wait for threads to finish
    pthread_join(writer_thread, NULL);
    pthread_join(reader_thread, NULL);

    // Close FIFO
    close(fifo_fd);

    return 0;
}
