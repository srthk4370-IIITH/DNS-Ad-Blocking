CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pthread
LDFLAGS := -pthread

TARGET := dns-adblocker
SOURCES := main.cpp sender.cpp dns.cpp upstream.cpp blocklist.cpp
OBJECTS := $(SOURCES:.cpp=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(LDFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)
