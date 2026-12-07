#include "audio.h"
#include "miniaudio/miniaudio.h"
#include "utils.h"

#include <fcntl.h>
#include <linux/input.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int main() {
    // seeded pseudo-rng for later
    srand(time(NULL));

    // preload audio bank and sounds
    AudioBank audio_bank;
    if (audio_preload(&audio_bank) != 0) {
        fprintf(stderr, "mechazilla: failed to preload AudioBank\n");
        return 1;
    }

    // keystroke read and audio playback loop
    struct input_event ev;
    int fd = open("/dev/input/event3", O_RDONLY);
    if (fd < 0) {
        fprintf(stderr, "mechazilla: failed to open input device\n");
        audio_cleanup(&audio_bank);
        return 1;
    }

    while (read(fd, &ev, sizeof(ev)) == sizeof(ev)) {
        if (ev.type != EV_KEY) continue;
        if (ev.value == 2) continue;

        SoundId sound_id;
        switch (ev.code) {
            case 14:
                sound_id = SND_BACKSPACE;
                break;
            case 28:
                sound_id = SND_ENTER;
                break;
            case 42:
            case 54:
                sound_id = SND_SHIFT;
                break;
            case 57:
                sound_id = SND_SPACE;
                break;
            case 15:
                sound_id = SND_TAB;
                break;
            default:
                sound_id = SND_GENERIC_1 + (rand() % 4);
                break;
        }

        audio_play(&audio_bank, sound_id, ev.value);
    }
    close(fd);

    // cleanup
    audio_cleanup(&audio_bank);

    return 0;
}
