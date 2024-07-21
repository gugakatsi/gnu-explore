#include <stdlib.h>
#include <stdio.h>

int main() {
    void *ptr = malloc(100); // Request 100 bytes of memory

    // Cast the pointer to different types
    char *char_ptr = (char *)ptr;
    int *int_ptr = (int *)ptr;
    double *double_ptr = (double *)ptr;

    // Print the addresses to see the alignment
    printf("Address returned by malloc: %p\n", ptr);
    printf("Address as char pointer: %p\n", char_ptr);
    printf("Address as int pointer: %p\n", int_ptr);
    printf("Address as double pointer: %p\n", double_ptr);

    free(ptr); // Don't forget to free the allocated memory
    return 0;
}
