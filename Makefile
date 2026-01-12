# Compiler and flags
CC = gcc
CFLAGS = -Iinclude -Wall -g

# Directories
SRC_DIR = src
BUILD_DIR = build
TARGET = C-Contact-Manager

# Source and object files
SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRC))

# Default target
all: $(TARGET)

# Link object files to create executable
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# Compile source files to object files in build/
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build files and executable
clean:
	rm -rf $(BUILD_DIR) $(TARGET)
