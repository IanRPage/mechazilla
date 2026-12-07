#include "utils.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

int ensure_dir(const char* dpath, bool create) {
    if (access(dpath, F_OK) != 0 && create) {
        return mkdir(dpath, S_IRWXU);
    }
    return access(dpath, F_OK);
}

int wav_path(char* path_buf, size_t buf_size, const char* name) {
    const char* home = getenv("HOME");
    if (!home) {
        fprintf(stderr, "getenv: no environment variable $HOME\n");
        return -1;
    }

    char base_path[PATH_SIZE];
    snprintf(base_path, sizeof(base_path), "%s/%s", home, MECHA_DATA_DIR);
    
    if (ensure_dir(base_path, /*create=*/true) != 0) {
        perror("mkdir");
        return -1;
    }

    snprintf(path_buf, buf_size, "%s/%s", base_path, name);

    return ensure_dir(path_buf, /*create=*/false);
}
