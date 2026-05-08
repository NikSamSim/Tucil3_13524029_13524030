CXX = g++
CXXFLAGS = -Wall -std=c++17 -Iheaders

# output
TARGET = main

# source files
SRC = $(wildcard *.cpp) \
    $(wildcard lib/*.cpp)

OBJ = $(SRC:.cpp=.o)

all: $(TARGET)

.PHONY: all clean

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)