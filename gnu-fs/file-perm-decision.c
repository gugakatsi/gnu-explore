#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdbool.h>
#include <string.h>

bool can_access_file(struct stat *file_stat, uid_t euid, gid_t egid, 
    gid_t *supplementary_gids, int ngids, int access_type) {
        // Check user owner perm
        if (euid == file_stat->st_uid) {
            if (access_type & R_OK && (file_stat->st_mode & 0400)) return true;
            if (access_type & W_OK && (file_stat->st_mode & 0200)) return true;
            if (access_type & X_OK && (file_stat->st_mode & 0100)) return true;
        }

        // Check group perm
        if (egid == file_stat->st_gid) {
            if (access_type & R_OK && (file_stat->st_mode & 0040)) return true;
            if (access_type & W_OK && (file_stat->st_mode & 0020)) return true;
            if (access_type & X_OK && (file_stat->st_mode & 0010)) return true;
        }

        // Check supplmntry group perms
        for(int i = 0; i < ngids; i++) {
            if (supplementary_gids[i] == file_stat->st_gid) {
                if (access_type & R_OK && (file_stat->st_mode & 0040)) return true;
                if (access_type & W_OK && (file_stat->st_mode & 0020)) return true;
                if (access_type & X_OK && (file_stat->st_mode & 0010)) return true;
            }
        }

        // Check other perms
        if (access_type & R_OK && (file_stat->st_mode & 0004)) return true;
        if (access_type & W_OK && (file_stat->st_mode & 0002)) return true;
        if (access_type & X_OK && (file_stat->st_mode & 0001)) return true;

        // Privileged user check
        if (euid == 0) { // assuming 0 is the UID for root
            if (access_type & X_OK) {
                return (file_stat->st_mode & (0100 | 0010 | 0001));
            }
            return true;
        }

        return false;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <filename> <access_type>\n", argv[0]);
        fprintf(stderr, "access_type: R_OK, W_OK, X_OK\n");
        exit(EXIT_FAILURE);
    }

    const char *filename = argv[1];
    int access_type = 0;
    if (strchr(argv[2], 'R')) access_type |= R_OK;
    if (strchr(argv[2], 'W')) access_type |= W_OK;
    if (strchr(argv[2], 'X')) access_type |= X_OK;

    struct stat file_stat;
    if (stat(filename, &file_stat) != 0) {
        perror("stat");
        exit(EXIT_FAILURE);
    }

    uid_t euid = geteuid();
    gid_t egid = getgid();
    int ngids = getgroups(0, NULL);
    gid_t supplementary_gids[ngids];
    getgroups(ngids, supplementary_gids);

    if (can_access_file(&file_stat, euid, egid, supplementary_gids, ngids, access_type)) {
        printf("Access granted to %s\n", filename);
    } else {
        printf("Access denied to %s\n", filename);
    }

    return 0;
}