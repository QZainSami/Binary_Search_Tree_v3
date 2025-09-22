# Makefile for Binary Tree Adventure Game

# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# Target executable
TARGET = tree_game

# Source files
SOURCES = main.cpp Game.cpp

# Header files
HEADERS = BinaryTree.h Game.h

# Object files
OBJECTS = $(SOURCES:.cpp=.o)

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# Compile source files to object files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -f $(OBJECTS) $(TARGET)

# Run the game
run: $(TARGET)
	./$(TARGET)

# Debug build
debug: CXXFLAGS += -g -DDEBUG
debug: clean $(TARGET)

# Install dependencies (if needed)
install:
	@echo "No external dependencies required for this project"
	@echo "Make sure you have a C++17 compatible compiler installed"

# Help
help:
	@echo "Available targets:"
	@echo "  all     - Build the game (default)"
	@echo "  clean   - Remove build files"
	@echo "  run     - Build and run the game"
	@echo "  debug   - Build with debug symbols"
	@echo "  help    - Show this help message"

.PHONY: all clean run debug install help