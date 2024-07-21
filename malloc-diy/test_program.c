// test_program.c
#include <stdio.h>
#include <stdlib.h>

int main() {
    void *ptr = malloc(128);
    if (ptr) {
        printf("Allocated memory at %p\n", ptr);
        free(ptr);
    } else {
        printf("Memory allocation failed\n");
    }
    return 0;
}
