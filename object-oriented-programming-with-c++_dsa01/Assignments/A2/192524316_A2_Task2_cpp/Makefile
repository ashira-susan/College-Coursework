CXX ?= g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude
LIB := src/billing.cpp
HDR := include/billing.hpp

.PHONY: all test demo sizes clean
all: predict three_ways test_billing

predict: src/predict.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

three_ways: src/three_ways.cpp $(LIB) $(HDR)
	$(CXX) $(CXXFLAGS) src/three_ways.cpp $(LIB) -o $@

test_billing: tests/test_billing.cpp $(LIB) $(HDR)
	$(CXX) $(CXXFLAGS) tests/test_billing.cpp $(LIB) -o $@

test: test_billing
	./test_billing

demo: predict three_ways
	./predict
	./three_ways

sizes: src/sizes.cpp $(HDR)
	$(CXX) $(CXXFLAGS) $< -o sizes_report
	./sizes_report

clean:
	rm -f predict three_ways test_billing sizes_report
