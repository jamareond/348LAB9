# Makefile /348Lab 9

CXX = g++
CXXFLAGS = -std=c++17 -Wall

TARGET = lab9
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET) input.txt

clean:
	rm -f $(TARGET)