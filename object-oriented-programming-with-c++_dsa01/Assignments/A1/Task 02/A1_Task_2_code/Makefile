CXX      ?= g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude
LIB      := $(wildcard src/*.cpp)

all: parking_demo parking_tests evidence expression_tests expressions predict wallet_tests procedural object_oriented case_tests gate macro_compare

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

wallet_tests: tests/test_wallet.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

procedural: apps/procedural.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

object_oriented: apps/object_oriented.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

access_compare.s: apps/access_compare.cpp
	$(CXX) -std=c++17 -O2 -S $^ -o $@

case_tests: tests/test_cases.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

gate: apps/gate.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

macro_compare: apps/macro_compare.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

overflow_demo: apps/overflow_demo.cpp
	$(CXX) -std=c++17 -O0 -fsanitize=signed-integer-overflow $^ -o $@

test: parking_tests expression_tests wallet_tests case_tests
	./parking_tests
	./expression_tests
	./wallet_tests
	./case_tests

clean:
	rm -f parking_demo parking_tests evidence expression_tests expressions predict wallet_tests procedural object_oriented case_tests gate macro_compare access_compare.s overflow_demo

.PHONY: all test clean
