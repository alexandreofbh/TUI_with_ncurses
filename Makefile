CXX = g++
CXXFLAGS = -std=c++11 -Wall
LDFLAGS = -lncurses

SRCS = Main.cpp SystemMonitor.cpp
OBJS = $(SRCS:.cpp=.o)

TARGET = SystemMonitor

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
