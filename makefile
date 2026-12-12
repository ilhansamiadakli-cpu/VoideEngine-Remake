BUILD_DIR := build
TARGET    := $(BUILD_DIR)/game/VoidGame

.PHONY: all build run clean rebuild log

all: build

build:
	@cmake -B $(BUILD_DIR)
	@cmake --build $(BUILD_DIR)
	@ln -sf $(BUILD_DIR)/compile_commands.json compile_commands.json

run: build
	@./$(TARGET)

clean:
	@rm -rf $(BUILD_DIR) compile_commands.json
log:
	@bat engine.log

rebuild: clean build