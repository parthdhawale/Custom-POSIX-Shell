
CXX := g++
CXXFLAGS := -Wall -Wextra -g
LDFLAGS := -lreadline
TARGET := shell

# List your source files explicitly (add/remove as needed)
SRCS := main.cpp io.cpp ls.cpp cd.cpp pinfo.cpp search.cpp history.cpp pipeline.cpp commands.h

OBJS := $(SRCS:.cpp=.o)
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.cpp commands.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run clean

