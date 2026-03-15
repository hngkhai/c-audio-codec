#include <stdio.h>
#include <stdlib.h>
#include "logger.h"
#include "wav_file.h"
#include "delta_codec.h"

int main(int argc, char *argv[]) {
    Logger_init("logs/process_log.txt");
    Logger_info("--- Starting Professional Audio Codec ---");

    // 1. READ THE ORIGINAL FILE
    Logger_info("Reading input/test.wav...");
    AudioData *original_audio = WavFile_read("input/test.wav");
    
    if (original_audio == NULL) {
        Logger_close();
        return 1;
    }

    // 2. LOAD OUR CODEC
    Codec my_codec = DeltaCodec_get();
    Logger_info("Loaded Codec successfully.");

    // 3. ENCODE (Compress it to 8-bit)
    Logger_info("Encoding...");
    AudioData *compressed_audio = my_codec.encode(original_audio);

    // --- NEW: SAVE THE ENCODED RAW DATA! ---
    // Because it's raw data (no WAV header), we use standard C file writing here.
    Logger_info("Saving encoded file to output/compressed.delta...");
    FILE *delta_out = fopen("output/compressed.delta", "wb");
    if (delta_out != NULL) {
        fwrite(compressed_audio->data, 1, compressed_audio->data_bytes, delta_out);
        fclose(delta_out);
    }

    // 4. DECODE (Expand it back to 24-bit)
    Logger_info("Decoding...");
    AudioData *decompressed_audio = my_codec.decode(compressed_audio);

    // 5. SAVE THE FINAL DECODED WAV
    Logger_info("Saving to output/delta_tested.wav...");
    WavFile_write("output/delta_tested.wav", decompressed_audio);

    Logger_info("========================================");
    Logger_info("        COMPRESSION REPORT              ");
    Logger_info("========================================");
    
    // Create a temporary string buffer to hold our text
    char report[256]; 

    // 1. Calculate the Bitrates (kbps)
    double orig_bitrate = (original_audio->sample_rate * original_audio->bit_depth * original_audio->num_channels) / 1000.0;
    double comp_bitrate = (compressed_audio->sample_rate * compressed_audio->bit_depth * compressed_audio->num_channels) / 1000.0;

    // 2. Print Original Stats
    snprintf(report, sizeof(report), "Original:   %.2f MB  |  %.0f kbps", 
             original_audio->data_bytes / (1024.0 * 1024.0), orig_bitrate);
    Logger_info(report);

    // 3. Print Compressed Stats
    snprintf(report, sizeof(report), "Compressed: %.2f MB  |  %.0f kbps", 
             compressed_audio->data_bytes / (1024.0 * 1024.0), comp_bitrate);
    Logger_info(report);

    // 4. Print the Space Savings Percentage!
    double savings = (1.0 - ((double)compressed_audio->data_bytes / original_audio->data_bytes)) * 100.0;
    snprintf(report, sizeof(report), "Space Saved: %.0f%%", savings);
    Logger_info(report);

    // 6. CLEAN UP MEMORY
    AudioData_destroy(original_audio);
    AudioData_destroy(compressed_audio);
    AudioData_destroy(decompressed_audio);

    Logger_info("Process complete. Shutting down.");
    Logger_close();
    return 0;
}