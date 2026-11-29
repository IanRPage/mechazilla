#include "miniaudio/miniaudio.h"
#include "utils.h"

#include <stdio.h>

int main() {
    printf("MECHAZILAAAAAA\n");

    ma_result result;
    ma_engine engine;

    result = ma_engine_init(NULL, &engine);
    if (result != MA_SUCCESS) {
        return -1;
    }

    char wav_fpath[PATH_SIZE];
    wav_path(wav_fpath, sizeof(wav_fpath), "wtf-boom.wav");

    ma_engine_play_sound(&engine, wav_fpath, NULL);

    printf("Press Enter to quit...");
    getchar();

    ma_engine_uninit(&engine);

    return 0;
}
