CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
CPPFLAGS = -Iinclude
TARGET = maze-craft
SMOKE_TARGET = smoke_test
MAZE_TEST_TARGET = maze_test
SRCS = src/main.cpp src/maze.cpp
LIB_SRCS = src/maze.cpp
OBJS = $(SRCS:.cpp=.o)

.PHONY: all clean sample test

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

src/%.o: src/%.cpp include/maze.hpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

$(SMOKE_TARGET): tests/smoke_test.cpp $(LIB_SRCS) include/maze.hpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -o $@ tests/smoke_test.cpp $(LIB_SRCS)

$(MAZE_TEST_TARGET): tests/maze_test.cpp $(LIB_SRCS) include/maze.hpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -o $@ tests/maze_test.cpp $(LIB_SRCS)

test: $(SMOKE_TARGET) $(MAZE_TEST_TARGET)
	./$(SMOKE_TARGET)
	./$(MAZE_TEST_TARGET)

sample: $(TARGET)
	./$(TARGET) --width 21 --height 11 --seed 7 --stats

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe $(SMOKE_TARGET) $(SMOKE_TARGET).exe $(MAZE_TEST_TARGET) $(MAZE_TEST_TARGET).exe
