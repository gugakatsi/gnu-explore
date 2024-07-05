#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <errno.h>

// Selector function to filter directory entries
int filter(const struct dirent *entry) {
    // Filter out entries whose names start with a dot (.)
    return entry->d_name[0] != '.';
}

int main(int argc, char *argv[]) {
    struct dirent **namelist;
    int n;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory_path>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Scan the directory, filter and sort the entries
    n = scandir(argv[1], &namelist, filter, alphasort);
    if (n == -1) {
        perror("scandir");
        exit(EXIT_FAILURE);
    }

    // Print the sorted and filtered entries
    printf("Directory entries:\n");
    for (int i = 0; i < n; i++) {
        printf("  %s\n", namelist[i]->d_name);
        free(namelist[i]);
    }
    free(namelist);

    return 0;
}
