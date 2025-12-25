CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -I./src
LDFLAGS = -lSDL2

SRC_DIRS = src src/core src/runtime src/graphics
SRCS = $(wildcard src/*.cpp) $(wildcard src/core/*.cpp) $(wildcard src/runtime/*.cpp) $(wildcard src/graphics/*.cpp)
OBJS = $(SRCS:.cpp=.o)

TARGET = jingle

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
