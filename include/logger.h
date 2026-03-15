// These #ifndef lines are called "Include Guards". 
// They prevent the compiler from accidentally reading this file twice and crashing.
#ifndef LOGGER_H
#define LOGGER_H

// Opens the text file so we can write to it
int Logger_init(const char *filepath);

// Writes a message to the screen AND the text file
void Logger_info(const char *message);

// Closes the text file safely
void Logger_close();

#endif