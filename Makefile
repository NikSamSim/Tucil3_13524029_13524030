CXX = g++

CXXFLAGS = -O1 -Wall -Wno-missing-braces -std=c++17 -I src/headers

ifeq ($(OS),Windows_NT)
	LDFLAGS = -lraylib -lopengl32 -lgdi32 -lwinmm -lcomdlg32
	EXECUTABLE = bin\main.exe
	RM = del
else
	LDFLAGS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
	EXECUTABLE = bin/main
	RM = rm -f
endif

SOURCES = src/main.cpp src/lib/Reader.cpp src/lib/Pathfinder.cpp src/lib/AStar.cpp src/lib/UCS.cpp src/lib/GBFS.cpp src/lib/BFS.cpp src/lib/GUI.cpp src/lib/GUIInput.cpp src/lib/FileDialog.cpp

# Target utama
all: compile run

# Target compile
compile:
	$(CXX) $(SOURCES) -o $(EXECUTABLE) $(CXXFLAGS) $(LDFLAGS)

# Target run
run:
	$(EXECUTABLE)

clean:
	$(RM) $(EXECUTABLE)
