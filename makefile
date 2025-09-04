CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

all: demo test

func.o: func.cpp func.hpp
$(CXX) $(CXXFLAGS) -c func.cpp

demo: demo.cpp func.o
$(CXX) $(CXXFLAGS) demo.cpp func.o -o demo

test: test.cpp func.o
$(CXX) $(CXXFLAGS) test.cpp func.o -o test

run_tests: test
./test > test_otp.txt

clean:
rm -f *.o demo test test_otp.txt

rebuild: clean all