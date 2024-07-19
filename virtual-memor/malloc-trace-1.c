#include <mcheck.h>
#include <stdlib.h>
#include <stdio.h>

int main() {
    mtrace();

    int *arr = (int *) malloc(10 * sizeof(int));
    if (!arr) {
        perror("malloc error");
        return 1;
    }

    arr = (int *) realloc(arr, 20 * sizeof(int));
    if (!arr) {
        perror("realloc failed");
        return 1;
    }
    
    free(arr);

    muntrace();

    return 0;
}