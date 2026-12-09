CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -O2
TARGET = lab10
SRC = main.cpp bst.cpp level_order.cpp
HEADERS = bst.hpp level_order.hpp

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

test: $(TARGET)
	./$(TARGET) --test

clean:
	rm -f $(TARGET)

.PHONY: all test clean
