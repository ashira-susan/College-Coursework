CXX      ?= g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude
LIB      := $(wildcard src/*.cpp)

all: parking_demo parking_tests evidence expression_tests expressions predict wallet_tests procedural object_oriented case_tests gate macro_compare config_tests city_sim config_bench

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

config_tests: tests/test_config.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

city_sim: apps/city_sim.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

config_bench: apps/config_bench.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

# ThreadSanitizer builds: race_demo should report a race, race_safe should not.
race_demo: apps/race_demo.cpp $(LIB)
	$(CXX) $(CXXFLAGS) -g -pthread -fsanitize=thread $^ -o $@

race_safe: apps/race_demo.cpp $(LIB)
	$(CXX) $(CXXFLAGS) -g -pthread -fsanitize=thread -DSAFE $^ -o $@

ledger_race: apps/ledger_race.cpp $(LIB)
	$(CXX) $(CXXFLAGS) -g -pthread -fsanitize=thread $^ -o $@

ledger_safe: apps/ledger_race.cpp $(LIB)
	$(CXX) $(CXXFLAGS) -g -pthread -fsanitize=thread -DSAFE $^ -o $@

overflow_demo: apps/overflow_demo.cpp
	$(CXX) -std=c++17 -O0 -fsanitize=signed-integer-overflow $^ -o $@

test: parking_tests expression_tests wallet_tests case_tests config_tests
	./parking_tests
	./expression_tests
	./wallet_tests
	./case_tests
	./config_tests

clean:
	rm -f parking_demo parking_tests evidence expression_tests expressions predict wallet_tests procedural object_oriented case_tests gate macro_compare config_tests city_sim config_bench race_demo race_safe ledger_race ledger_safe access_compare.s overflow_demo

.PHONY: all test clean
