#include <stdio.h>
#include <sys/stat.h>
#include <errno.h>
#include <unistd.h>

// Define makedev for systems that don't have it
#ifndef makedev
#define makedev(major, minor) \
    ((dev_t)((((unsigned int)(major) & 0xfff) << 8) | ((unsigned int)(minor) & 0xff) | (((unsigned int)(major) & ~0xfff) << 12)))
#endif

int main() {
    const char *filename = "/tmp/myspecialfile";
    mode_t mode = S_IFCHR | 0666;  // Character device with read/write permissions for all users

    // Manually create a device number from major and minor numbers
    int major = 1;   // Major number for memory devices
    int minor = 7;   // Minor number for the null device
    dev_t dev = makedev(major, minor);

    if (mknod(filename, mode, dev) < 0) {
        perror("mknod");
        return 1;
    }

    printf("Special file %s created successfully\n", filename);

    // Optionally, remove the file after creation for cleanup
    // unlink(filename);

    return 0;
}
