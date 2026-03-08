# Compiler settings
CXX = g++
CXXFLAGS = -Wall -Wextra -g -std=c++17 -Iinclude -Isrc -MMD -MP

# Directories
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin
DATA_DIR = data

# SFML libraries
LIBS = -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

# Executable name
TARGET = $(BIN_DIR)/game

# Find all .cpp files recursively in src/
SRCS = $(shell find $(SRC_DIR) -name '*.cpp')

# Map .cpp -> .o and .d file paths
OBJS = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))
DEPS = $(OBJS:.o=.d)

# Default target
all: directories $(TARGET)

# Create directories
directories:
	mkdir -p $(OBJ_DIR) $(BIN_DIR)
	@$(foreach dir,$(sort $(dir $(OBJS))), mkdir -p $(dir);)

# Link executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LIBS)

# Compile .cpp → .o + .d
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run
run: all
	cp -r $(DATA_DIR) $(BIN_DIR)
	MESA_LOADER_DRIVER_OVERRIDE=swrast LIBGL_ALWAYS_SOFTWARE=1 $(TARGET)

# Clean
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

# Rebuild
rebuild: clean all

# Automatically include dependency files
-include $(DEPS)

.PHONY: all clean rebuild run directories