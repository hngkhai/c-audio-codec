#include "wav_file.h"
#include "logger.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// We hide your trusty 44-byte Cookie Cutter safely inside this file!
#pragma pack(push, 1)
typedef struct {
    char riff_header[4];    uint32_t wav_size;      char wave_header[4];
    char fmt_header[4];     uint32_t fmt_chunk_size;uint16_t audio_format;
    uint16_t num_channels;  uint32_t sample_rate;   uint32_t byte_rate;
    uint16_t block_align;   uint16_t bit_depth;
    char data_header[4];    uint32_t data_bytes;
} WavHeader;
#pragma pack(pop)

AudioData* WavFile_read(const char *filepath) {
    FILE *file = fopen(filepath, "rb");
    if (file == NULL) {
        Logger_info("ERROR: Could not open WAV file.");
        return NULL;
    }

    // 1. Read the header using your cookie cutter
    WavHeader header;
    fread(&header, sizeof(WavHeader), 1, file);

    // 2. Rent our secure container using the stats we just read!
    AudioData *audio = AudioData_create(
        header.data_bytes, 
        header.num_channels, 
        header.sample_rate, 
        header.bit_depth
    );

    if (audio == NULL) {
        fclose(file);
        return NULL;
    }

    // 3. Scoop the audio directly into our secure container's warehouse
    fread(audio->data, 1, audio->data_bytes, file);
    
    fclose(file);
    Logger_info("Successfully loaded WAV file into memory!");
    
    return audio; // Return the filled container back to main()
}

int WavFile_write(const char *filepath, AudioData *audio) {
    if (audio == NULL || audio->data == NULL) return -1;

    FILE *file = fopen(filepath, "wb");
    if (file == NULL) {
        Logger_info("ERROR: Could not create output WAV file.");
        return -1;
    }

    // 1. Build a brand new header from scratch using our container's stats!
    WavHeader header;
    memcpy(header.riff_header, "RIFF", 4);
    memcpy(header.wave_header, "WAVE", 4);
    memcpy(header.fmt_header,  "fmt ", 4);
    memcpy(header.data_header, "data", 4);
    
    header.fmt_chunk_size = 16;
    header.audio_format = 1; // Uncompressed PCM
    header.num_channels = audio->num_channels;
    header.sample_rate = audio->sample_rate;
    header.bit_depth = audio->bit_depth;
    header.data_bytes = audio->data_bytes;
    
    // The exact math required by WAV format standards
    header.block_align = audio->num_channels * (audio->bit_depth / 8);
    header.byte_rate = audio->sample_rate * header.block_align;
    header.wav_size = audio->data_bytes + 36; 

    // 2. Save the header, then save the giant warehouse of audio bytes
    fwrite(&header, sizeof(WavHeader), 1, file);
    fwrite(audio->data, 1, audio->data_bytes, file);

    fclose(file);
    Logger_info("Successfully saved brand new WAV file to hard drive!");
    return 0;
}

