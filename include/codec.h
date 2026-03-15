#ifndef CODEC_H
#define CODEC_H

#include "audio_data.h"

// THE STRATEGY PATTERN
// This struct doesn't hold data; it holds specific instructions (functions).
typedef struct {
    const char *name;
    
    // Function Pointers:
    // They take an AudioData in, do math on it, and return a brand new AudioData out.
    AudioData* (*encode)(AudioData *input);
    AudioData* (*decode)(AudioData *input);
} Codec;

#endif