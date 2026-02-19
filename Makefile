CXX = g++
CXXFLAGS = -g -O0 -Wall

all: buggy_program

buggy_program: buggy_program.cpp
	$(CXX) $(CXXFLAGS) -o buggy_program buggy_program.cpp

clean:
	rm -f buggy_program
