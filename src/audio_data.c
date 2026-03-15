#include "audio_data.h"
#include "logger.h"
#include <stdlib.h>

AudioData* AudioData_create(uint32_t bytes, uint16_t channels, uint32_t sample_rate, uint16_t bit_depth) {
    // 1. Rent a tiny box to hold our stats (the AudioData struct itself)
    AudioData *audio = malloc(sizeof(AudioData));
    if (audio == NULL) {
        Logger_info("ERROR: Failed to allocate AudioData struct.");
        return NULL;
    }

    // 2. Rent the giant warehouse for the actual audio data bytes
    audio->data = malloc(bytes);
    if (audio->data == NULL) {
        Logger_info("ERROR: Failed to allocate audio buffer.");
        free(audio); // Clean up the tiny box if the giant warehouse fails
        return NULL;
    }

    // 3. Fill in the stats safely inside our container
    audio->data_bytes = bytes;
    audio->num_channels = channels;
    audio->sample_rate = sample_rate;
    audio->bit_depth = bit_depth;

    return audio;
}

void AudioData_destroy(AudioData *audio) {
    // We check for NULL so the program doesn't crash if we try to destroy an empty box
    if (audio != NULL) {
        if (audio->data != NULL) {
            free(audio->data); // 1. Empty the warehouse
        }
        free(audio); // 2. Destroy the stat box
    }
}