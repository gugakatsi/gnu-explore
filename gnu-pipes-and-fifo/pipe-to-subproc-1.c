#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *fp;
    char path[1035];

    // Open the command for reading
    fp = popen("ls -l", "r");
    if (fp == NULL) {
        perror("popen");
        exit(EXIT_FAILURE);
    }

    // Open a pipe to the "more" command for paging
    FILE *pager = popen("more", "w");
    if (pager == NULL) {
        perror("popen (more)");
        pclose(fp);
        exit(EXIT_FAILURE);
    }

    // Read the output a line at a time - output it to the pager
    while (fgets(path, sizeof(path), fp) != NULL) {
        fputs(path, pager);
    }

    // Close the pipes
    pclose(fp);
    pclose(pager);

    return 0;
}
