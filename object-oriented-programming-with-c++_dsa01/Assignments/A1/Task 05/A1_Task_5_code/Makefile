CXX      ?= g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude
LIB      := $(wildcard src/*.cpp)

all: parking_demo parking_tests evidence expression_tests expressions predict

parking_demo: apps/main.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

parking_tests: tests/test_parking.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

evidence: apps/evidence.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

expression_tests: tests/test_expressions.cpp src/Money.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

expressions: apps/expressions.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

predict: apps/predict.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

overflow_demo: apps/overflow_demo.cpp
	$(CXX) -std=c++17 -O0 -fsanitize=signed-integer-overflow $^ -o $@

test: parking_tests expression_tests
	./parking_tests
	./expression_tests

clean:
	rm -f parking_demo parking_tests evidence expression_tests expressions predict overflow_demo

.PHONY: all test clean
