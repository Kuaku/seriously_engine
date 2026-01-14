# Emscripten compiler
EMCC = emcc

# Directories
SRC_DIR = src
BUILD_DIR = build
ENGINE_DIR = $(SRC_DIR)/engine

# Find all .cpp files recursively in src directory
SOURCES = $(wildcard $(SRC_DIR)/*.cpp) \
          $(wildcard $(ENGINE_DIR)/core/*.cpp) \
          $(wildcard $(ENGINE_DIR)/ecs/*.cpp) \
          $(wildcard $(ENGINE_DIR)/systems/*.cpp)

# Output file
OUTPUT = $(BUILD_DIR)/game.js

# Compiler flags
CFLAGS = -s USE_SDL=2 -s WASM=1 -s ALLOW_MEMORY_GROWTH=1 -I$(SRC_DIR) -I$(ENGINE_DIR)

# Build target
all: $(BUILD_DIR) $(OUTPUT) copy_html

# Create build directory
$(BUILD_DIR):
	if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)

$(OUTPUT): $(SOURCES)
	$(EMCC) $(SOURCES) -o $(OUTPUT) $(CFLAGS)

# Copy HTML file to build directory
copy_html:
	if exist $(SRC_DIR)\index.html (copy /Y $(SRC_DIR)\index.html $(BUILD_DIR)\index.html) else (copy /Y index.html $(BUILD_DIR)\index.html)

# Clean build artifacts
clean:
	if exist $(BUILD_DIR) rmdir /S /Q $(BUILD_DIR)

# Run a local server for testing (serves from build directory)
serve:
	cd $(BUILD_DIR) && python -m http.server 8000

.PHONY: all clean serve copy_html
