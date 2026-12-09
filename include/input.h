#ifndef INPUT_H
#define INPUT_H

#include "audio.h"

#include <stdbool.h>

/*
 * `input_loop` is the main keyboard input loop that runs inside `src/main.c`.
 * It receives `audio_bank`, type `AudioBank*` (refer to `inlcude/audio.h`),
 * which needs to be set up before running this.
 *
 * On any type of failure `input_loop` returns -1, otherwise it'll return 0.
 */
int input_loop(AudioBank* audio_bank);

#endif
