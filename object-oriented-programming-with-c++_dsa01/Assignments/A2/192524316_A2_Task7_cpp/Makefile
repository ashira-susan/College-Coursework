CXX ?= g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Iinclude
LIB := src/menu_item.cpp src/order.cpp
HDR := include/menu_item.hpp include/order.hpp

.PHONY: all test demo clean
all: cafe struct_version design test_order

cafe: src/main.cpp $(LIB) $(HDR)
	$(CXX) $(CXXFLAGS) src/main.cpp $(LIB) -o $@

struct_version: src/struct_version.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

design: src/design.cpp src/menu_item.cpp $(HDR)
	$(CXX) $(CXXFLAGS) src/design.cpp src/menu_item.cpp -o $@

test_order: tests/test_order.cpp $(LIB) $(HDR)
	$(CXX) $(CXXFLAGS) tests/test_order.cpp $(LIB) -o $@

test: test_order
	./test_order

demo: cafe struct_version design
	./cafe
	./struct_version
	./design

clean:
	rm -f cafe struct_version design test_order
