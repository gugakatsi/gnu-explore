#include <stdio.h>
#include <stdlib.h>
#include <ftw.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

int display_info(const char *fpath, const struct stat *sb, int typeflag) {
    switch (typeflag) {
        case FTW_F:
            printf("F: %s\n", fpath);
            break;
        case FTW_D:
            printf("D: %s\n", fpath);
            break;
        case FTW_DNR:
            printf("DNR: %s\n", fpath);
            break;
        case FTW_NS:
            printf("NS: %s\n", fpath);
            break;
        default:
            printf("?: %s\n", fpath);
            break;
    }
    return 0;  // To tell ftw() to continue
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory_path>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    if (ftw(argv[1], display_info, 20) == -1) {
        perror("ftw");
        exit(EXIT_FAILURE);
    }

    return 0;
}
