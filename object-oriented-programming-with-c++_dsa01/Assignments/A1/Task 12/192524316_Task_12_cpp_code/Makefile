CXX ?= g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude
HDR := $(wildcard include/*.hpp)
LIB := src/fee.cpp src/permit.cpp

.PHONY: all test demo clean
all: evaluate test_design

evaluate: src/evaluate.cpp $(HDR)
	$(CXX) $(CXXFLAGS) src/evaluate.cpp -o $@

test_design: tests/test_design.cpp $(LIB) $(HDR)
	$(CXX) $(CXXFLAGS) tests/test_design.cpp $(LIB) -o $@

test: test_design
	./test_design

demo: evaluate
	./evaluate

clean:
	rm -f evaluate test_design
