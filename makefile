CC := gcc
CFLAGS :=  -Wall -Wextra -Wno-implicit-function-declaration -fsanitize=address,undefined
OBJ_DIR := out
CORE_DIR := core
TARGET := rshell

CORE_FILES := $(wildcard $(CORE_DIR)/*.c)
OBJ_FILES := $(patsubst $(CORE_DIR)/%.c, $(OBJ_DIR)/%.o, $(CORE_FILES))

MAIN := main.c
MAIN_O := $(OBJ_DIR)/main.o

.PHONY: clean all run

all: $(TARGET)

$(TARGET): $(OBJ_FILES) $(MAIN_O)
	$(CC) $(CFLAGS) $^ -o $@
$(MAIN_O): $(MAIN) | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@
$(OBJ_DIR)/%.o: $(CORE_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)
run: $(TARGET)
	./$(TARGET)
clean:
	rm -rf $(OBJ_DIR) $(TARGET)