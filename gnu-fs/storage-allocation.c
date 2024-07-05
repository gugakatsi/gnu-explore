// The posix_fallocate function is used to pre-allocate storage for a file, 
// which helps avoid fragmentation and ensures that sufficient disk space 
// is available before writing data. This can be particularly useful 
// when dealing with large files or memory-mapped I/O. Below is an 
// explanation and an example of how to use posix_fallocate in a practical scenario.
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int fd;
void *start;
size_t len;

int add(off_t at, void *block, size_t size) {
    if (at + size > len) {
        // Resize the file and remap
        size_t ps = sysconf(_SC_PAGESIZE);
        size_t ns = (at + size + ps - 1) & ~(ps - 1);
        void *np;

        // Pre-allocate storage
        if (posix_fallocate(fd, 0, ns) != 0) {
            perror("posix_fallocate");
            return -1;
        }

        // Truncate the file to the new size
        if (ftruncate(fd, ns) < 0) {
            perror("ftruncate");
            return -1;
        }

        // Remap the file with the new size
        np = mmap(NULL, ns, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
        if (np == MAP_FAILED) {
            perror("mmap");
            return -1;
        }

        // Unmap the previous mapping
        if (start != NULL) {
            munmap(start, len);
        }

        start = np;
        len = ns;
    }

    // Copy the block of data to the desired location in the memory-mapped area
    memcpy((char *)start + at, block, size);
    return 0;
}

int main() {
    // Example usage
    fd = open("example3.txt", O_RDWR | O_CREAT, 0644);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Initial mmap
    start = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (start == MAP_FAILED) {
        perror("mmap");
        close(fd);
        return 1;
    }
    len = 4096;

    // Adding some data
    char data[] = "Hello, world!";
    if (add(0, data, sizeof(data)) < 0) {
        perror("add");
        munmap(start, len);
        close(fd);
        return 1;
    }

    // Adding more data beyond the initial size
    char more_data[] = " This is more data.";
    if (add(4096, more_data, sizeof(more_data)) < 0) {
        perror("add");
        munmap(start, len);
        close(fd);
        return 1;
    }

    // Cleanup
    munmap(start, len);
    close(fd);
    return 0;
}
