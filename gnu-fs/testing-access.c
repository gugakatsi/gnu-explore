// When creating files in Unix-like systems, the permissions 
// are specified by a mode argument in functions like open or mkdir. 
// However, the actual permissions applied to the file are affected by 
// the process’s file creation mask, or umask. 
// <The umask defines which permission bits should be disabled when a file is created>

// File Creation Mask (umask):

// - The umask is a value that determines the permissions that will 
//   be turned off when a new file is created.
// - For example, if the umask is set to disable write permissions 
//   for "other" users (0022), the creation of a file with mode 0666 will 
//   result in permissions 0644 (read and write for owner, read for group and others).

// Specifying Permissions:
// - Programs usually specify the desired permissions 
//   explicitly when creating a file.
// - These specified permissions are then masked by the umask to 
//   determine the final permissions for the new file.
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

mode_t read_umask() {
    mode_t mask = umask(0); // Set umask to 0 to get the current umask
    umask(mask); // Restore prev mask
    return mask;
}

int change_permission(const char *filename, mode_t mode) {
    if (chmod(filename, mode) == -1) {
        perror("chmod");
        return -1;
    }
    return 0;
}

int main() {
    const char *filename = "example.txt";
    mode_t initial_mode = 0666; // Read n write for all
    mode_t new_mode = 0644; // Read and write for owner, read for group and others

    int fd = open(filename, O_CREAT | O_WRONLY, initial_mode);
    if (fd == -1) {
        perror("open");
        return 1;
    }
    close(fd);
    
    printf("Current umask: %04o\n", read_umask());

    // Change perm
    if (change_permission(filename, new_mode) == -1) {
        return 1;
    }

    printf("Permissions for '%s' changed to %04o\n", filename, new_mode);
    return 0;
}

