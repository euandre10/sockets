# Compiler options
CC = gcc
CF = -Wall -Wextra -Werror

# Folders
INC_DIR = include
SRC_DIR = sources
OBJ_DIR = build

# Files
TARGET = main
SOURCES = $(wildcard $(SRC_DIR)/*.c)
BUILD = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SOURCES))

# Rules
all: $(BUILD)
	$(CC) $(CF) -I$(INC_DIR) $^ -o $(TARGET)

clean: # Only available for Linux, sorry.
	rm -rf $(OBJ_DIR) $(TARGET)

.PHONY: all clean

# Dependencies
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CF) -I$(INC_DIR) -c $< -o $@

$(OBJ_DIR):
	@mkdir $@