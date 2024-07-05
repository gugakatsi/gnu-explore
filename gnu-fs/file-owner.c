#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>

void change_owner_group(const char *filename, uid_t owner, gid_t group) {
    if (chown(filename, owner, group) == 0) {
        printf("Successfully changed owner and group of %s\n", filename);
    } else {
        perror("chown");
    }
} 

void change_owner_group_fd(int fd, uid_t owner, gid_t group) {
    if (fchown(fd, owner, group) == 0) {
        printf("Successfully changed owner and group of file descriptor %d\n", fd);
    } else {
        perror("fchown");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <filename> <new_owner_uid> <new_group_gid>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *filename = argv[1];
    uid_t new_owner = (uid_t) atoi(argv[2]);
    gid_t new_group = (gid_t) atoi(argv[3]);

    // Change owner and group using filename
    change_owner_group(filename, new_owner, new_group);

    // Open the file and change owner and group using file desc
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }
    
    change_owner_group_fd(fd, new_owner, new_group);

    close(fd);
    return 0;
}
