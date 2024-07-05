#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>

void print_file_attributes(const char *filename, struct stat *file_stat) {
    // File type
    printf("File: %s\n", filename);
    printf("File type: ");
    switch (file_stat->st_mode & S_IFMT) {
        case S_IFBLK:  printf("block device\n"); break;
        case S_IFCHR:  printf("character device\n"); break;
        case S_IFDIR:  printf("directory\n"); break;
        case S_IFIFO:  printf("FIFO/pipe\n"); break;
        case S_IFLNK:  printf("symlink\n"); break;
        case S_IFREG:  printf("regular file\n"); break;
        case S_IFSOCK: printf("socket\n"); break;
        default:       printf("unknown?\n"); break;
    }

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
