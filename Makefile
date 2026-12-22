CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Iinclude

SOURCES = src/main.cpp src/creatureClass.cpp src/mazeClass.cpp
OBJECTS = $(SOURCES:src/%.cpp=build/%.o)

# Windows and Linux/macOS use different commands, so check which one it is
ifeq ($(OS),Windows_NT)
  SHELL = cmd.exe
  TARGET = mazeSolver.exe
  CLEAN = if exist build rmdir /S /Q build & if exist $(TARGET) del /Q $(TARGET)
else
  TARGET = mazeSolver
  CLEAN = rm -rf build $(TARGET)
endif

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

build:
	mkdir build

build/%.o: src/%.cpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	$(CLEAN)
