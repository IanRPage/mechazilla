#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>
#include <stddef.h>

#define PATH_SIZE 4096
#define MECHA_DATA_DIR ".local/share/mechazilla"

int ensure_dir(const char* dpath, bool create);
int wav_path(char* path_buf, size_t buf_size, const char* name);

#endif
