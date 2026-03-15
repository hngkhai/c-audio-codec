# This is the name of our final application
APP_NAME = codec_app

# The compiler we are using
CC = gcc

# Compiler flags: 
# -Wall means "Show all warnings"
# -Iinclude means "Look in the 'include' folder for .h files"
CFLAGS = -Wall -Iinclude

# Find all the .c files in the src folder
SRC_FILES = $(wildcard src/*.c)

# The default rule when you type 'make'
all:
	$(CC) $(CFLAGS) $(SRC_FILES) -o $(APP_NAME)

# A rule to clean up old compiled files
clean:
	rm -f $(APP_NAME)