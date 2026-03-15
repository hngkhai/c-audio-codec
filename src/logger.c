#include "logger.h"
#include <stdio.h>
#include <time.h> // We include this to get real-world timestamps!

// This pointer remembers our open text file.
// The word 'static' is crucial here: it means ONLY this specific .c file 
// is allowed to touch 'log_file'. It makes our variable truly private!
static FILE *log_file = NULL;

int Logger_init(const char *filepath) {
    // "a" means Append. If the file exists, we add to the bottom of it.
    // If we used "w", it would delete your old logs every time you run the program!
    log_file = fopen(filepath, "a"); 
    
    if (log_file == NULL) {
        printf("Error: Could not create log file at %s\n", filepath);
        return -1; // -1 is the industry standard for "Error"
    }
    return 0; // 0 is the industry standard for "Success"
}

void Logger_info(const char *message) {
    // 1. Get the current time and format it
    time_t now;
    time(&now);
    char *date = ctime(&now);
    date[24] = '\0'; // Sneaky trick: remove the invisible "Enter" key ctime adds to the end

    // 2. Print to the terminal screen
    printf("[%s] INFO: %s\n", date, message);

    // 3. Print to the text file
    if (log_file != NULL) {
        fprintf(log_file, "[%s] INFO: %s\n", date, message);
        
        // fflush forces the computer to save the text to the hard drive IMMEDIATELY,
        // rather than waiting for the program to finish. 
        fflush(log_file); 
    }
}

void Logger_close() {
    if (log_file != NULL) {
        fclose(log_file);
        log_file = NULL; // Good habit: always reset pointers to NULL after freeing/closing them
    }
}