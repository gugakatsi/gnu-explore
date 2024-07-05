#include <stdio.h>
#include <dirent.h>

static int one(const struct dirent *unused) {
    return 1;
}

int main() {
    struct dirent **eps;
    int n;

    n = scandir("./", &eps, one, alphasort);
    if (n >= 0) {
        int cnt = 0;
        for (cnt = 0; cnt < n; cnt++) 
            puts(eps[cnt]->d_name);
    } else {
        perror("scandir");
    }
    
    return 0;
}