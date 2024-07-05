#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <stdlib.h>

int main() {
    DIR *dp;
    struct dirent *ep;

    dp = opendir("./");
    if (dp != NULL) {
        while (ep = readdir(dp)) 
            puts(ep->d_name);
        closedir(dp);
    } else{
        perror("opendir");
        return EXIT_FAILURE;
    }

    return 0;
}

