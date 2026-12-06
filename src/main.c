#include "audio.h"
#include "miniaudio/miniaudio.h"
#include "utils.h"

#include <stdbool.h>
#include <stdio.h>

int main() {
    printf("MECHAZILAAAAAA\n");

    // setup audio bank and preload it and sounds
    AudioBank audio_bank;
    audio_preload(&audio_bank);

    // keystroke and audio playback loop
    audio_play(&audio_bank, SND_ENTER, true);

    // cleanup
    audio_cleanup(&audio_bank);

    return 0;
}
