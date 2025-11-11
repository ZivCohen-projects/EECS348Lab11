CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = lab11
SOURCES = main.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET) *.o
