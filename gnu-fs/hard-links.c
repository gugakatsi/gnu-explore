#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>

int main() {
    const char *existing_file = "hard-1.txt";
    const char *new_link = "hard-1-new-0.txt";
    
    if (link(existing_file, new_link) == -1) {
        perror("link");
        exit(EXIT_FAILURE);
    }

    printf("Created hard link from %s to %s\n", existing_file, new_link);

    return 0;
}
