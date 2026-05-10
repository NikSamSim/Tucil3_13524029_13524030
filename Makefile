CXX := g++

SRC_DIR := src
BUILD_DIR := build
BIN_DIR := bin

SOURCES := \
	$(SRC_DIR)/main.cpp \
	$(SRC_DIR)/lib/Reader.cpp \
	$(SRC_DIR)/lib/Pathfinder.cpp \
	$(SRC_DIR)/lib/AStar.cpp \
	$(SRC_DIR)/lib/UCS.cpp \
	$(SRC_DIR)/lib/GBFS.cpp \
	$(SRC_DIR)/lib/BFS.cpp \
	$(SRC_DIR)/lib/GUI.cpp \
	$(SRC_DIR)/lib/GUIInput.cpp \
	$(SRC_DIR)/lib/FileDialog.cpp

OBJECTS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))

CXXFLAGS := -O1 -Wall -Wno-missing-braces -std=c++17 -I$(SRC_DIR)/headers

ifeq ($(OS),Windows_NT)
	TARGET := $(BIN_DIR)/main.exe
	RAYLIB_FLAGS := -lraylib -lopengl32 -lgdi32 -lwinmm -lcomdlg32
	MKDIR_CMD = if not exist "$(subst /,\,$(@D))" mkdir "$(subst /,\,$(@D))"
	CLEAN_CMD = if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)" & if exist "$(BIN_DIR)" rmdir /s /q "$(BIN_DIR)"
	RUN_CMD := .\$(subst /,\,$(TARGET))
else
	TARGET := $(BIN_DIR)/main
	RAYLIB_FLAGS := $(shell pkg-config --libs raylib 2>/dev/null || echo -lraylib -lGL -lm -lpthread -ldl -lrt -lX11)
	RAYLIB_CFLAGS := $(shell pkg-config --cflags raylib 2>/dev/null)
	CXXFLAGS += $(RAYLIB_CFLAGS)
	MKDIR_CMD = mkdir -p $(@D)
	CLEAN_CMD = rm -rf "$(BUILD_DIR)" "$(BIN_DIR)"
	RUN_CMD := ./$(TARGET)
endif

.PHONY: all compile run clean clean-all

all: compile run

compile: $(TARGET)

$(TARGET): $(OBJECTS)
	@$(MKDIR_CMD)
	@$(CXX) $(OBJECTS) -o $@ $(RAYLIB_FLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@$(MKDIR_CMD)
	@$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	@$(RUN_CMD)

clean:
	@$(CLEAN_CMD)

clean-all: clean
