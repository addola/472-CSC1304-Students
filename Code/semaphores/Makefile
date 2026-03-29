# Compiler to use
CC = gcc

# Compiler flags
# -Wall: Enable all warnings
# -g: Add debugging information
# -pthread: Link with the POSIX threads library (Required for semaphores)
CFLAGS = -Wall -g -pthread

# The names of the source files
SRCS = binary_semaphore.c counting_semaphore.c

# The names of the executables to build (removes .c extension)
TARGETS = binary_semaphore counting_semaphore

# Default target: Build all executables
all: $(TARGETS)

# Rule to build the binary_semaphore executable
binary_semaphore: binary_semaphore.c
	$(CC) $(CFLAGS) -o binary_semaphore binary_semaphore.c

# Rule to build the counting_semaphore executable
counting_semaphore: counting_semaphore.c
	$(CC) $(CFLAGS) -o counting_semaphore counting_semaphore.c

# Clean target: Remove executables
clean:
	rm -f $(TARGETS)
