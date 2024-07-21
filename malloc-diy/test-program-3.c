// test_program_3.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

void list_files() {
    DIR *d;
    struct dirent *dir;
    size_t count = 0, capacity = 10;
    char **filenames = malloc(capacity * sizeof(char *));
    if (!filenames) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    d = opendir(".");
    if (!d) {
        perror("opendir");
        free(filenames);
        exit(EXIT_FAILURE);
    }

    while ((dir = readdir(d)) != NULL) {
        if (count >= capacity) {
            capacity *= 2;
            char **temp = realloc(filenames, capacity * sizeof(char *));
            if (!temp) {
                perror("realloc");
                for (size_t i = 0; i < count; i++) {
                    free(filenames[i]);
                }
                free(filenames);
                closedir(d);
                exit(EXIT_FAILURE);
            }
            filenames = temp;
        }
        filenames[count] = strdup(dir->d_name);
        if (!filenames[count]) {
            perror("strdup");
            for (size_t i = 0; i < count; i++) {
                free(filenames[i]);
            }
            free(filenames);
            closedir(d);
            exit(EXIT_FAILURE);
        }
        count++;
    }
    closedir(d);

    printf("Files in current directory:\n");
    for (size_t i = 0; i < count; i++) {
        printf("%s\n", filenames[i]);
        free(filenames[i]);
    }
    free(filenames);
}

int main() {
    list_files();
    return EXIT_SUCCESS;
}
