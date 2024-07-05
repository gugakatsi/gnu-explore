#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

void print_file_attributes(const char *filename) {
    struct stat file_stat;
    if (stat(filename, &file_stat) == -1) {
        perror("stat");
        exit(EXIT_FAILURE);
    }

    // File type
    printf("File: %s\n", filename);
    printf("File type: ");
    switch (file_stat.st_mode & S_IFMT) {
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
    printf("Permissions: %o\n", file_stat.st_mode & 0777);

    // Owner and group
    printf("Owner: %s\n", getpwuid(file_stat.st_uid)->pw_name);
    printf("Group: %s\n", getgrgid(file_stat.st_gid)->gr_name);

    // Size
    printf("Size: %ld bytes\n", file_stat.st_size);

    // Last access time
    printf("Last access: %s", ctime(&file_stat.st_atime));

    // Last modification time
    printf("Last modification: %s", ctime(&file_stat.st_mtime));

    // Last status change time
    printf("Last status change: %s", ctime(&file_stat.st_ctime));

    // Number of blocks
    printf("Blocks: %ld\n", file_stat.st_blocks);

    // Optimal block size
    printf("Optimal block size: %u bytes\n", file_stat.st_blksize);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    print_file_attributes(argv[1]);
    return 0;
}
