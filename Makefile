CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -O2
TARGET = lab21
SRC = main.cpp dijkstra.cpp dijkstra_array.cpp
HEADERS = graph.hpp pq.hpp dijkstra.hpp dijkstra_array.hpp

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

test: $(TARGET)
	./$(TARGET) --test

bench: $(TARGET)
	./$(TARGET) --bench

clean:
	rm -f $(TARGET)

.PHONY: all test bench clean
