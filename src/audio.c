#include "audio.h"
#include "utils.h"

#include <stddef.h>
#include <stdio.h>
#include <unistd.h>

int audio_preload(AudioBank* bank) {
    ma_result result;
    if ((result = ma_engine_init(NULL, &bank->engine)) != MA_SUCCESS) {
        fprintf(stderr, "miniaudio: error initializing ma_engine: %d\n", result);
        return result;
    }

    char wav_dir_path[PATH_SIZE];
    if (wav_path(wav_dir_path, sizeof(wav_dir_path), "cherry") != 0) {
        fprintf(stderr, "mechazilla: error obtaining audio source files\n");
        return -1;
    }

    const char* names[SND_COUNT] = {
        "backspace", "enter", "shift", "space", "tab",
        "generic-1", "generic-2", "generic-3", "generic-4"
    };

    const char* states[2] = { "up", "down" };

    char wav_file[PATH_SIZE];
    for (size_t i = 0; i < SND_COUNT; i++) {
        for (size_t s = 0; s < 2; s++) {
            snprintf(wav_file, sizeof(wav_file), "%s/%s-%s.wav",
                     wav_dir_path, names[i], states[s]);

            if (access(wav_file, F_OK) != 0) {
                fprintf(stderr, "mechazilla: unable to find wav file: %s\n",
                        wav_file);
                continue;
            }

            result = ma_sound_init_from_file(&bank->engine, wav_file,
                                             MA_SOUND_FLAG_DECODE, NULL,
                                             NULL, &bank->sounds[i][s]);
            if (result != MA_SUCCESS) {
                fprintf(stderr, "miniaudio: unable to load sound: %s\n",
                        wav_file);
                continue;
            }
        }
    }

    return 0;
}

void audio_play(AudioBank* bank, SoundId sound_id, bool pressed) {
    ma_sound* snd = &bank->sounds[sound_id][pressed ? 1 : 0];
    ma_sound_seek_to_pcm_frame(snd, 0);
    ma_sound_start(snd);
}

void audio_cleanup(AudioBank* bank) {
    for (size_t i = 0; i < SND_COUNT; i++) {
        ma_sound_uninit(&bank->sounds[i][0]);
        ma_sound_uninit(&bank->sounds[i][1]);
    }
    ma_engine_uninit(&bank->engine);
}
