# Compiler
CC = gcc

# Directories
SRC_DIR = src
INCLUDE_DIR = include
OBJ_DIR = obj

# Compiler flags
CFLAGS = -Wall -Wextra -I$(INCLUDE_DIR) -I/opt/homebrew/include

# Linker flags
LDFLAGS = -L/opt/homebrew/lib -lraylib -framework CoreVideo -framework IOKit -framework Cocoa -framework GLUT -framework OpenGL

# Target executable
TARGET = game

# Source files
SRCS = main.c $(SRC_DIR)/player.c $(SRC_DIR)/maze.c $(SRC_DIR)/collision.c $(SRC_DIR)/pickup.c $(SRC_DIR)/network.c

# Object files
OBJS = $(OBJ_DIR)/main.o $(OBJ_DIR)/player.o $(OBJ_DIR)/maze.o $(OBJ_DIR)/collision.o $(OBJ_DIR)/pickup.o $(OBJ_DIR)/network.o

# Default target
all: $(TARGET)

# Build the game
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Create obj directory if it doesn't exist
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Compile main.c
$(OBJ_DIR)/main.o: main.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Compile source files from src/
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Run the game
run: $(TARGET)
	./$(TARGET)

# Clean build files
clean:
	rm -rf $(OBJ_DIR) $(TARGET)

# Phony targets
.PHONY: all run clean

