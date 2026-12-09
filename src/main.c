#include "audio.h"
#include "input.h"
#include "miniaudio/miniaudio.h"
#include "utils.h"

#include <stdio.h>

int main() {
    // preload audio bank and sounds
    AudioBank audio_bank;
    if (audio_preload(&audio_bank) != 0) {
        fprintf(stderr, "mechazilla: failed to preload AudioBank\n");
        return 1;
    }

    // main keystroke loop
    int result = input_loop(&audio_bank);

    // cleanup
    audio_cleanup(&audio_bank);

    return result;
}
