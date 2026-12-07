CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -fsanitize=address,undefined
OBJ_DIR := out
CORE_DIR := core
TARGET := rshell

CORE_FILES := $(wildcard $(CORE_DIR)/*.cpp)
OBJ_FILES := $(patsubst $(CORE_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(CORE_FILES))

MAIN := main.cpp
MAIN_O := $(OBJ_DIR)/main.o

.PHONY: clean all run

all: $(TARGET)

$(TARGET): $(OBJ_FILES) $(MAIN_O)
	$(CXX) $(CXXFLAGS) $^ -o $@
$(MAIN_O): $(MAIN) | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@
$(OBJ_DIR)/%.o: $(CORE_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)
run: $(TARGET)
	./$(TARGET)
clean:
	rm -rf $(OBJ_DIR) $(TARGET)
