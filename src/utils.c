#include "utils.h"

#include <sys/stat.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

int ensure_dir(const char* dpath) {
    if (access(dpath, F_OK) != 0) {
        return mkdir(dpath, S_IRWXU);
    }
    return 0;
}

int wav_path(char* path_buf, size_t buf_size, const char* name) {
    const char* home = getenv("HOME");
    if (!home) {
        return -1;
    }

    char base_path[PATH_SIZE];
    snprintf(base_path, sizeof(base_path), "%s/%s", home, MECHA_DATA_DIR);
    
    if (ensure_dir(base_path) != 0) {
        perror("mkdir");
        return -1;
    }

    snprintf(path_buf, buf_size, "%s/%s", base_path, name);

    return 0;
}
