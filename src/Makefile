# Compiler and flags
CXX = gcc
CXXFLAGS = -Wall -std=c17 -I..

# Target executable and object files
TARGET = wordlab
OBJS = main.o modes.o reader.o score.o

# Default rule (runs when you type 'make')
all: $(TARGET)

# Link object files into the final binary
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile .c files into .o files
score.o: score.c score.h ../points.h

%.o: %.c
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean up build artifacts
.PHONY: clean
clean:
	rm -f $(TARGET) $(OBJS)
