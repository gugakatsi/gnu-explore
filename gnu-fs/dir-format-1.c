#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>

int main() {
    struct dirent *entry;
    DIR *dir = opendir(".");

    if (dir == NULL) {
        perror("opendir");
        return EXIT_FAILURE;
    }
    
    while ((entry = readdir(dir)) != NULL) {
        printf("Name: %s", entry->d_name);

        switch (entry->d_type) {
            case DT_REG:  printf(" (Regular file)"); break;
            case DT_DIR:  printf(" (Directory)"); break;
            case DT_FIFO: printf(" (FIFO)"); break;
            case DT_SOCK: printf(" (Socket)"); break;
            case DT_CHR:  printf(" (Character device)"); break;
            case DT_BLK:  printf(" (Block device)"); break;
            case DT_LNK:  printf(" (Symbolic link)"); break;
            default:      printf(" (Unknown type)"); break;        
        }
        printf("\n");
    }

    closedir(dir);
    return 0;
}