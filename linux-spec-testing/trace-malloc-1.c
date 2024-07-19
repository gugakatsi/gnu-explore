#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <mcheck.h>

void print_trace_data() {
    FILE *file = fopen(getenv("MALLOC_TRACE"), "r");
    if (file == NULL) {
        perror("Error opening trace file");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        printf("%s", line);
    }

    fclose(file);
}

int main() {
    mtrace();  // Enable memory allocation tracing

    // Your memory allocation code here
    int *arr = (int *)malloc(10 * sizeof(int));
    arr = (int *)realloc(arr, 20 * sizeof(int));
    // free(arr);
    sleep(10);

    // muntrace();  // Disable memory allocation tracing

    print_trace_data();  // Print trace data at the end of the program

    return 0;
}
