CXX      ?= g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude
LIB      := $(wildcard src/*.cpp)
HDR      := $(wildcard include/cafeteria/*.hpp)
BIN      := cafeteria_demo cafeteria_tests load_test define_before_use priciest_ref three_returns priciest_tests

all: $(BIN)

cafeteria_demo: apps/main.cpp $(LIB) $(HDR)
	$(CXX) $(CXXFLAGS) apps/main.cpp $(LIB) -o $@

cafeteria_tests: tests/test_cafeteria.cpp $(LIB) $(HDR)
	$(CXX) $(CXXFLAGS) tests/test_cafeteria.cpp $(LIB) -o $@

load_test: apps/load_test.cpp $(LIB) $(HDR)
	$(CXX) $(CXXFLAGS) apps/load_test.cpp $(LIB) -o $@

define_before_use: apps/define_before_use.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

priciest_ref: apps/priciest_ref.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

three_returns: apps/three_returns.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

priciest_tests: tests/test_priciest.cpp apps/priciest_ref.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

test: cafeteria_tests priciest_tests
	./cafeteria_tests
	./priciest_tests

clean:
	rm -f $(BIN) drift

.PHONY: all test clean
