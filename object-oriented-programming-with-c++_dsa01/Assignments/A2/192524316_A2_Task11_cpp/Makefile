CXX ?= g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Iinclude
BIN := friends public_data conversion timing_O0 timing_O2 test_orders

.PHONY: all test demo time clean
all: $(BIN)

friends public_data conversion: %: src/%.cpp
	$(CXX) $(CXXFLAGS) -O2 $< -o $@

timing_O0: src/timing.cpp src/designs.cpp
	$(CXX) $(CXXFLAGS) -O0 $< -o $@

timing_O2: src/timing.cpp src/designs.cpp
	$(CXX) $(CXXFLAGS) -O2 $< -o $@

test_orders: tests/test_orders.cpp include/order.hpp
	$(CXX) $(CXXFLAGS) -O2 $< -o $@

test: test_orders
	./test_orders

demo: friends public_data conversion
	./friends
	./public_data
	./conversion

time: timing_O0 timing_O2
	./timing_O0
	./timing_O2

clean:
	rm -f $(BIN)
