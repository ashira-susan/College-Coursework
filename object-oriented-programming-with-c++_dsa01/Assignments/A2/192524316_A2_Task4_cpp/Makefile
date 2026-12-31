CXX ?= g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Iinclude

.PHONY: all test demo bench size clean
all: macro_traps test_billing

macro_traps: src/macro_traps.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

test_billing: tests/test_billing.cpp include/billing.hpp
	$(CXX) $(CXXFLAGS) $< -o $@

test: test_billing
	./test_billing

demo: macro_traps
	./macro_traps

bench: src/bench.cpp
	@for o in O0 O2; do echo "-$$o"; for v in 1 2 3 4; do \
	$(CXX) $(CXXFLAGS) -$$o -DVARIANT=$$v $< -o bench_run && ./bench_run; done; done

size: src/sizes.cpp
	@for o in O0 O2; do \
	$(CXX) $(CXXFLAGS) -$$o -c $< -o call.o; \
	$(CXX) $(CXXFLAGS) -$$o -DFORCE -c $< -o forced.o; \
	echo "-$$o"; size call.o forced.o; done

clean:
	rm -f macro_traps test_billing bench_run call.o forced.o
