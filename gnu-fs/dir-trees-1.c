#define _XOPEN_SOURCE 500 // Required for nftw for some systems
#include <stdio.h>
#include <stdlib.h>
#include <ftw.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

struct dir_stats {
    int regular_files;
    int directories;
    int symbolic_links;
    int others;
    off_t total_size;
};

// Global variable for statistics
struct dir_stats stats = {0};

int process_file(const char *fpath, const struct stat *sb, int typeflag, struct FTW *ftwbuf) {
    // Ignore errors like inaccessible dirs
    if (typeflag == FTW_NS) {
        printf("Skipping: %s (Error accessing file)\n", fpath);
        return 0;
    }

    // Print indentation based on the depth in the directory tree
    for (int i = 0; i < ftwbuf->level; i++) {
        printf("  ");
    }

    // Determine file type and update statistics
    switch (typeflag) {
        case FTW_F:
            printf("File: %s, Size: %ld bytes\n", fpath, (long)sb->st_size);
            stats.regular_files++;
            stats.total_size += sb->st_size;
            break;
        case FTW_D:
            printf("Directory: %s\n", fpath);
            stats.directories++;
            break;
        case FTW_SL:
            printf("Symbolic Link: %s\n", fpath);
            stats.symbolic_links++;
            break;
        default:
            printf("Other: %s\n", fpath);
            stats.others++;
            break;
    }

    return 0;  // Tell nftw() to continue
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory_path>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int flags = FTW_PHYS; // Follow physical links only

    // Traverse directory hierarchy with nftw
    if (nftw(argv[1], process_file, 20, flags) == -1) {
        perror("nftw");
        exit(EXIT_FAILURE);
    }

    // Print stats
    printf("\nSummary:\n");
    printf("Regular Files: %d\n", stats.regular_files);
    printf("Directories: %d\n", stats.directories);
    printf("Symbolic Links: %d\n", stats.symbolic_links);
    printf("Other: %d\n", stats.others);
    printf("Total Size of Regular Files: %ld bytes\n", (long)stats.total_size);

    return 0;
}
