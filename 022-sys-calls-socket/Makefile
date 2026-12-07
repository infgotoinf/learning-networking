.PHONY: build run clean help


# === Project configuration ===
# --- Variables ---
PROJECT_NAME     ?= main
PROJECT_LANGUAGE ?= C
BUILD_DIR  ?= build/$(BUILD_TYPE)


# --- CMake variables ---
# CMAKE_C_COMPILER_LAUNCHER   ?= ccache
# CMAKE_CXX_COMPILER_LAUNCHER ?= ccache
CMAKE_C_STANDARD   ?= 23
CMAKE_CXX_STANDARD ?= 23
CMAKE_GENERATOR    ?= Ninja


# Makefile targets
all: help

build:
	cmake -B $(BUILD_DIR) -DPROJECT_NAME=$(PROJECT_NAME) -DPROJECT_LANGUAGE=$(PROJECT_LANGUAGE) \
		-DCMAKE_C_STANDARD=$(CMAKE_C_STANDARD) -DCMAKE_CXX_STANDARD=$(CMAKE_CXX_STANDARD) -G $(CMAKE_GENERATOR)
	cmake --build $(BUILD_DIR)

run: build
	cd $(BUILD_DIR)/$(PROJECT_NAME) && ./$(PROJECT_NAME)

debrun: build
	cd $(BUILD_DIR)/$(PROJECT_NAME) && gdb-dashboard $(PROJECT_NAME)

clean:
	rm -rf $(BUILD_DIR)

help:
	@echo "Usage:"
	@echo "  make <COMMAND> [VARIABLE=VALUE]"
	@echo ""
	@echo "Targets:"
	@echo "  build  Build project"
	@echo "  run    Build and run executable"
	@echo "  clean  Remove build folder"
	@echo "  help   Prints this message"
	@echo ""
	@echo "Variables:"
	@echo "  PROJECT_NAME      The name of execautable"
	@echo "                    Current value: $(PROJECT_NAME)"
	@echo ""
	@echo "  PROJECT_LANGUAGE  The primary language used for the project. Set to C if it has no C++ code and set to C++ if it has"
	@echo "                    Current value: $(PROJECT_LANGUAGE)"
	@echo "                    Possible values: C, C++"
	@echo ""
	@echo "  BUILD_DIR         Directory where the project will be built"
	@echo "                    Current value: $(BUILD_DIR)"
	@echo ""
	@echo "CMake variables:"
	@echo "   CMAKE_C_COMPILER_LAUNCHER    Current value: $(CMAKE_C_COMPILER_LAUNCHER)"
	@echo "   CMAKE_CXX_COMPILER_LAUNCHER  Current value: $(CMAKE_CXX_COMPILER_LAUNCHER)"
	@echo "   CMAKE_C_STANDARD             Current value: $(CMAKE_C_STANDARD)"
	@echo "   CMAKE_CXX_STANDARD           Current value: $(CMAKE_CXX_STANDARD)"
	@echo "   CMAKE_GENERATOR              Current value: $(CMAKE_GENERATOR)"
	@echo ""
	@echo "Examples:"
	@echo "  make build"
	@echo "  make run"
	@echo "  make clean"
