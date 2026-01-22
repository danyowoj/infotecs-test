CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -fPIC
LDFLAGS  = -shared

TARGET = liblogger.so
SRC    = src/logger.cpp
INC    = -Iinclude

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(INC) $(LDFLAGS) $^ -o $@

clean:
	rm -f $(TARGET)
