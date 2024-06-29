#include <stdlib.h>
#include <stdio.h>

int main() {
    int status;

    status = system("ls -l");
    if (status == -1) {
        perror("system");
    } else {
        printf("Command executed with status: %d\n", status);
    }

    return 0;
}

