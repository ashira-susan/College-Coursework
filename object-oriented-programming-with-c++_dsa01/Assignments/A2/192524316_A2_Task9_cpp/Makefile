CXX ?= g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Iinclude -pthread

.PHONY: all test demo clean
all: predict scopes global_version blocks test_tokens

predict: src/predict.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

scopes: src/scopes.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

global_version: src/global_version.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

blocks: src/blocks.cpp src/token_office.cpp include/token_office.hpp
	$(CXX) $(CXXFLAGS) src/blocks.cpp src/token_office.cpp -o $@

test_tokens: tests/test_tokens.cpp src/counter_token.cpp src/token_office.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

test: test_tokens
	./test_tokens

demo: predict scopes global_version blocks
	./predict
	./scopes
	./global_version
	./blocks

clean:
	rm -f predict scopes global_version blocks test_tokens
