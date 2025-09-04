CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
TARGET = lexer
SRCDIR = src
SOURCES = $(SRCDIR)/main.cpp $(SRCDIR)/lexer.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

test: $(TARGET)
	./$(TARGET)

.PHONY: all clean test