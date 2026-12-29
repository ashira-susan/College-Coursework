cmake_minimum_required(VERSION 3.14)
project(SmartParking CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(parking src/Money.cpp src/Session.cpp src/PricingRule.cpp
            src/FeeCalculator.cpp src/InputParser.cpp src/Wallet.cpp src/ExitGate.cpp)
target_include_directories(parking PUBLIC include)

add_executable(parking_demo apps/main.cpp)
add_executable(evidence apps/evidence.cpp)
add_executable(parking_tests tests/test_parking.cpp)
target_link_libraries(parking_demo parking)
target_link_libraries(evidence parking)
target_link_libraries(parking_tests parking)

enable_testing()
add_test(NAME parking_tests COMMAND parking_tests)

add_executable(predict apps/predict.cpp)
add_executable(expressions apps/expressions.cpp)
add_executable(expression_tests tests/test_expressions.cpp)
target_link_libraries(expressions parking)
target_link_libraries(expression_tests parking)
add_test(NAME expression_tests COMMAND expression_tests)

add_executable(procedural apps/procedural.cpp)
add_executable(object_oriented apps/object_oriented.cpp)
add_executable(wallet_tests tests/test_wallet.cpp)
target_link_libraries(procedural parking)
target_link_libraries(object_oriented parking)
target_link_libraries(wallet_tests parking)
add_test(NAME wallet_tests COMMAND wallet_tests)

add_executable(gate apps/gate.cpp)
add_executable(case_tests tests/test_cases.cpp)
target_link_libraries(gate parking)
target_link_libraries(case_tests parking)
add_test(NAME case_tests COMMAND case_tests)

add_executable(macro_compare apps/macro_compare.cpp)
target_link_libraries(macro_compare parking)
