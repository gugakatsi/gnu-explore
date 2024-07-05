#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

void create_temp_file() {
    // Using tmpfile() to create a temporary file
    FILE *tmp_file = tmpfile();
    if (tmp_file == NULL) {
        perror("Failed to create temporary file");
        return;
    }

    fprintf(tmp_file, "This is a temporary file created using tmpfile()\n");
    fclose(tmp_file);
    printf("Temporary file created and automatically deleted.\n");
}

void create_temp_file_with_name() {
    // Using tmpnam() to generate a temporary file name
    char tmp_name[L_tmpnam];
    if (tmpnam(tmp_name) == NULL) {
        perror("Failed to generate temporary file name");
        return;
    }

    printf("Generated temporary file name: %s\n", tmp_name);

    // Opening the temporary file with fopen
    FILE *tmp_file = fopen(tmp_name, "w+");
    if (tmp_file == NULL) {
        perror("Failed to open temporary file");
        return;
    }

    fprintf(tmp_file, "This is a temporary file created using tmpnam()\n");
    fclose(tmp_file);
    printf("Temporary file created.\n");
}

void create_temp_file_securely() {
    // Using mkstemp() to create a secure temporary file
    char template[] = "/tmp/exampleXXXXXX";
    int fd = mkstemp(template);
    if (fd == -1) {
        perror("Failed to create temporary file securely");
        return;
    }

    printf("Created temporary file securely: %s\n", template);

    // Writing to the temporary file
    const char *content = "This is a secure temporary file created using mkstemp()\n";
    if (write(fd, content, strlen(content)) == -1) {
        perror("Failed to write to temporary file");
        close(fd);
        return;
    }

    close(fd);
    printf("Temporary file created securely.\n");
}

void create_temp_directory() {
    // Using mkdtemp() to create a temporary directory
    char template[] = "/tmp/exampleXXXXXX";
    if (mkdtemp(template) == NULL) {
        perror("Failed to create temporary directory");
        return;
    }

    printf("Created temporary directory: %s\n", template);
}

int main() {
    create_temp_file();
    create_temp_file_with_name();
    create_temp_file_securely();
    create_temp_directory();

    return 0;
}
