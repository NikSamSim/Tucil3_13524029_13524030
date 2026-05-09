CXX = g++

CXXFLAGS = -O1 -Wall -Wno-missing-braces -std=c++17 -I src/headers

LDFLAGS = -lraylib -lopengl32 -lgdi32 -lwinmm

SOURCES = src/main.cpp src/lib/Reader.cpp src/lib/GUI.cpp


EXECUTABLE = bin\main.exe

# Target utama
all: compile run

# Target compile
compile:
	$(CXX) $(SOURCES) -o $(EXECUTABLE) $(CXXFLAGS) $(LDFLAGS)

# Target run
run:
	$(EXECUTABLE)

clean:
	del $(EXECUTABLE)