CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
TARGET = student_management
OBJECTS = main.o student.o student_manager.o

# Default target
all: $(TARGET)

# Link the executable
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET)

# Compile main.c
main.o: main.c student_manager.h
	$(CC) $(CFLAGS) -c main.c

# Compile student.c
student.o: student.c student.h
	$(CC) $(CFLAGS) -c student.c

# Compile student_manager.c
student_manager.o: student_manager.c student_manager.h student.h
	$(CC) $(CFLAGS) -c student_manager.c

# Clean build files
clean:
	rm -f $(OBJECTS) $(TARGET) $(TARGET).exe

# Clean and rebuild
rebuild: clean all

.PHONY: all clean rebuild