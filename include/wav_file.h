#ifndef WAV_FILE_H
#define WAV_FILE_H

#include "audio_data.h"

// Reads a file from the hard drive and packs it into our secure AudioData container
AudioData* WavFile_read(const char *filepath);

// Takes our AudioData container and saves it back to the hard drive as a playable file
int WavFile_write(const char *filepath, AudioData *audio);

#endif