CXX ?= g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Iinclude

.PHONY: all test demo clean
all: cafe surprises design test_billing

cafe: src/main.cpp src/billing.cpp include/billing.hpp
	$(CXX) $(CXXFLAGS) src/main.cpp src/billing.cpp -o $@

surprises: src/surprises.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

design: src/design.cpp src/billing.cpp include/billing.hpp
	$(CXX) $(CXXFLAGS) src/design.cpp src/billing.cpp -o $@

test_billing: tests/test_billing.cpp src/billing.cpp src/overloads.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

test: test_billing
	./test_billing

demo: cafe surprises design
	./cafe
	./surprises
	./design

clean:
	rm -f cafe surprises design test_billing
