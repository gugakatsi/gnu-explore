// 1. Access Time (st_atime): The last time the file was read.
// 2. Modification Time (st_mtime): The last time the file was modified.
// 3. Change Time (st_ctime): The last time the file's metadata (e.g., permissions or owner) was changed.

// These time stamps are stored in the stat structure and represented as time_t objects. 
// Microsecond precision is provided by st_atime_usec, st_mtime_usec, and st_ctime_usec.
#include <stdio.h>
#include <stdlib.h>
#include <utime.h>
#include <errno.h>

void set_file_times(const char* filename) {
    struct utimbuf new_times;
    new_times.actime = 300;
    new_times.modtime = 600;
    
    if (utime(filename, &new_times) == 0) {
        printf("Successfully updated times for %s\n", filename);
    } else {
        perror("utime");
    }
}

int main() {
    set_file_times("example.txt");
    return 0;
}

