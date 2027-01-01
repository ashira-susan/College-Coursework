CXX      ?= g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude
LIB      := $(wildcard src/*.cpp)
HDR      := $(wildcard include/cafeteria/*.hpp)
BIN      := cafeteria_demo cafeteria_tests load_test define_before_use priciest_ref three_returns priciest_tests predict_overload overload_rules alternatives overload_tests array_demo container_compare array_tests menu_array lifetime_trace copy_cost pointer_array total_timing menu_tests original_design patched_design revised_demo design_tests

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

predict_overload: apps/predict_overload.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

overload_rules: apps/overload_rules.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

alternatives: apps/alternatives.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

overload_tests: tests/test_overload.cpp $(LIB) $(HDR)
	$(CXX) $(CXXFLAGS) tests/test_overload.cpp $(LIB) -o $@

array_demo: apps/array_demo.cpp $(LIB) $(HDR)
	$(CXX) $(CXXFLAGS) apps/array_demo.cpp $(LIB) -o $@

container_compare: apps/container_compare.cpp $(HDR)
	$(CXX) $(CXXFLAGS) $< -o $@

array_tests: tests/test_array.cpp $(HDR)
	$(CXX) $(CXXFLAGS) $< -o $@

menu_array: apps/menu_array.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

lifetime_trace: apps/lifetime_trace.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

copy_cost: apps/copy_cost.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

pointer_array: apps/pointer_array.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

total_timing: apps/total_timing.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

menu_tests: tests/test_menu.cpp apps/menu_array.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

original_design: apps/original_design.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

patched_design: apps/patched_design.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

revised_demo: apps/revised_demo.cpp $(LIB) $(HDR)
	$(CXX) $(CXXFLAGS) apps/revised_demo.cpp $(LIB) -o $@

design_tests: tests/test_design_change.cpp $(LIB) $(HDR)
	$(CXX) $(CXXFLAGS) tests/test_design_change.cpp $(LIB) -o $@

test: design_tests menu_tests cafeteria_tests priciest_tests overload_tests array_tests
	./cafeteria_tests
	./priciest_tests
	./overload_tests
	./array_tests
	./menu_tests
	./design_tests

clean:
	rm -f $(BIN) drift

.PHONY: all test clean
