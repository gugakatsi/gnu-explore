#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>

// Function to print the file type
void print_file_type(mode_t mode) {
    if (S_ISREG(mode)) {
        printf("regular file\n");
    } else if (S_ISDIR(mode)) {
        printf("directory\n");
    } else if (S_ISCHR(mode)) {
        printf("character device\n");
    } else if (S_ISBLK(mode)) {
        printf("block device\n");
    } else if (S_ISFIFO(mode)) {
        printf("FIFO/pipe\n");
    } else if (S_ISLNK(mode)) {
        printf("symlink\n");
    } else if (S_ISSOCK(mode)) {
        printf("socket\n");
    } else {
        printf("unknown\n");
    }
}

void print_file_attributes(const char *filename, struct stat *file_stat) {
    // File type
    printf("File: %s\n", filename);
    printf("File type: ");
    print_file_type(file_stat->st_mode);

    // Permissions
    printf("Permissions: %o\n", file_stat->st_mode & 0777);

    // Owner and group
    printf("Owner UID: %d\n", file_stat->st_uid);
    printf("Group GID: %d\n", file_stat->st_gid);

    // Size
    printf("Size: %ld bytes\n", file_stat->st_size);

    // Last access time
    printf("Last access: %s", ctime(&file_stat->st_atime));

    // Last modification time
    printf("Last modification: %s", ctime(&file_stat->st_mtime));

    // Last status change time
    printf("Last status change: %s", ctime(&file_stat->st_ctime));

    // Number of blocks
    printf("Blocks: %ld\n", file_stat->st_blocks);

    // Optimal block size
    printf("Optimal block size: %u bytes\n", file_stat->st_blksize);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *filename = argv[1];
    struct stat file_stat;

    // Using stat
    if (stat(filename, &file_stat) == 0) {
        printf("Using stat:\n");
        print_file_attributes(filename, &file_stat);
    } else {
        perror("stat");
    }

    // Using lstat
    if (lstat(filename, &file_stat) == 0) {
        printf("\nUsing lstat:\n");
        print_file_attributes(filename, &file_stat);
    } else {
        perror("lstat");
    }

    // Using fstat
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    if (fstat(fd, &file_stat) == 0) {
        printf("\nUsing fstat:\n");
        print_file_attributes(filename, &file_stat);
    } else {
        perror("fstat");
    }

    close(fd);

    return 0;
}
