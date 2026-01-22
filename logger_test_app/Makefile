CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

all: logger_test

logger_test: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp \
		-I../logger/include \
		-L.. -llogger \
		-o logger_test

clean:
	rm -f logger_test
