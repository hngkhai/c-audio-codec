#include "delta_codec.h"
#include "logger.h"
#include <stdlib.h>
#include <stdint.h>

// --- 1. THE ENCODER MATH ---
AudioData* Delta_encode(AudioData *input) {
    if (input == NULL || input->data == NULL) return NULL;
    
    if (input->bit_depth != 24) {
        Logger_info("ERROR: Delta Codec only supports 24-bit audio right now.");
        return NULL;
    }

    uint32_t total_samples = input->data_bytes / 3;
    
    // Rent a NEW tiny warehouse for the compressed 8-bit output
    AudioData *output = AudioData_create(total_samples, input->num_channels, input->sample_rate, 8);
    if (output == NULL) return NULL;
    
    int32_t previous_sample = 0;
    
    for (uint32_t i = 0, sample_idx = 0; i < input->data_bytes; i += 3, sample_idx++) {
        // Reconstruct the 24-bit sample
        int32_t current_sample = (input->data[i+2] << 16) | (input->data[i+1] << 8) | input->data[i];
        
        // Fix the negative numbers (Sign Extension)
        if (current_sample & 0x800000) {
            current_sample = current_sample | 0xFF000000;
        }

        // Calculate the Delta and shrink it!
        int32_t delta = (current_sample - previous_sample) / 4096; 
        
        // Clip it so it fits in our 8-bit box
        if (delta > 127)  delta = 127;
        if (delta < -128) delta = -128;

        // Save it to our new container
        output->data[sample_idx] = (int8_t)delta;
        
        // Track the speaker cone exactly like the decoder will
        previous_sample = previous_sample + (delta * 4096); 
    }
    
    Logger_info("Delta Encoding Complete: Shrunk 24-bit audio to 8-bit!");
    return output;
}

// --- 2. THE DECODER MATH ---
AudioData* Delta_decode(AudioData *input) {
    if (input == NULL || input->data == NULL) return NULL;
    
    if (input->bit_depth != 8) {
        Logger_info("ERROR: Delta Decoder expects 8-bit compressed audio.");
        return NULL; 
    }

    uint32_t output_bytes = input->data_bytes * 3;
    
    // Rent a NEW giant warehouse to hold the expanded 24-bit audio
    AudioData *output = AudioData_create(output_bytes, input->num_channels, input->sample_rate, 24);
    if (output == NULL) return NULL;

    int32_t running_total = 0;
    
    for (uint32_t i = 0; i < input->data_bytes; i++) {
        // Read the 8-bit instruction, cast it, and multiply it back up!
        int32_t actual_jump = ((int8_t)input->data[i]) * 4096;
        running_total = running_total + actual_jump;

        // Smash the running total back into three 1-byte Lego bricks
        output->data[i * 3]     = running_total & 0xFF;         
        output->data[i * 3 + 1] = (running_total >> 8) & 0xFF;  
        output->data[i * 3 + 2] = (running_total >> 16) & 0xFF;
    }
    
    Logger_info("Delta Decoding Complete: Restored audio to 24-bit!");
    return output;
}

// --- 3. THE WIRING ---
// We pack our two math functions into the generic Codec blueprint and return it
Codec DeltaCodec_get() {
    Codec c;
    c.name = "Delta Encoder (4096 Scale)";
    c.encode = Delta_encode;  // Plug in the encoder
    c.decode = Delta_decode;  // Plug in the decoder
    return c;
}