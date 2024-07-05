#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void create_file(const char *filename) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        handle_error("open");
    }
    const char *content = "Blue velvet\n";
    write(fd, content, 12);
    close(fd);
}

int main() {
    const char *oldname = "original_file.txt";
    const char *newname = "renamed_file.txt";

    create_file(oldname);
    printf("Created file: %s\n", oldname);

    if (rename(oldname, newname) == -1) {
        handle_error("rename");
    }
    printf("Renamed file from %s to %s\n", oldname, newname);

    if (access(newname, F_OK) == 0) {
        printf("File %s exists.\n", newname);
    } else {
        handle_error("access");
    }

    // Cleanup
    if (unlink(newname) == -1) {
        handle_error("unlink");
    }
    printf("Deleted file: %s\n", newname);

    return 0;
}


