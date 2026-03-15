#ifndef AUDIO_DATA_H
#define AUDIO_DATA_H

#include <stdint.h>

// This is our secure container for audio memory
typedef struct {
    uint8_t *data;          // The actual audio bytes (the giant warehouse)
    uint32_t data_bytes;    // Total size of the warehouse
    uint16_t num_channels;  // 1 for Mono, 2 for Stereo
    uint32_t sample_rate;   // e.g., 44100
    uint16_t bit_depth;     // e.g., 24
} AudioData;

// Constructor: Rents the memory and sets up the stats
AudioData* AudioData_create(uint32_t bytes, uint16_t channels, uint32_t sample_rate, uint16_t bit_depth);

// Destructor: Safely returns the memory to the computer
void AudioData_destroy(AudioData *audio);

#endif