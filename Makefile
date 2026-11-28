CXX = g++
CXXFLAGS = -std=c++17
LDLIBS = -lgdi32
TARGET = kali-os-3d.exe
SOURCES = main.cpp base.cpp

.PHONY: all build run

all: build

build: $(TARGET)

$(TARGET): $(SOURCES) main.h base.h
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) -mwindows $(LDLIBS)

run: build
	./$(TARGET)
