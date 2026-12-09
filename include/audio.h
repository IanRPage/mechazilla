#ifndef AUDIO_H
#define AUDIO_H

#include "miniaudio/miniaudio.h"

#include <stdbool.h>

/*
 * `SoundId` enum assigns ordinal values to the distinct sounds different keys
 * can make.
 *
 * `SND_GENERIC_X` is for any keystroke that's not Backspace, Enter,
 * Shift, Space, and Tab. And there's 4 to support a bit of randomization when
 * pressing a key.
 */
typedef enum {
    SND_BACKSPACE = 0,
    SND_ENTER,
    SND_SHIFT,
    SND_SPACE,
    SND_TAB,
    SND_GENERIC_1,
    SND_GENERIC_2,
    SND_GENERIC_3,
    SND_GENERIC_4,
    SND_COUNT
} SoundId;

/**
 * `AudioBank` struct holds both the miniaudio engine (high-level API) and an
 * array of the sounds. This gets preloaded at the start of main.
 *
 * `sounds` is a 2D array representing the two states (up or down) of each
 * `SND_COUNT` number of sounds used. Index into `sounds` using the ordinal
 * value of whichever `SoundId` enum, and then 0 for released and 1 for pressed.
 */
typedef struct {
    ma_engine engine;
    ma_sound  sounds[SND_COUNT][2];
} AudioBank;

int audio_preload(AudioBank* bank);
void audio_play(AudioBank* bank, SoundId sound_id, bool pressed);
void audio_cleanup(AudioBank* bank);

#endif
