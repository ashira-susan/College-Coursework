cmake_minimum_required(VERSION 3.14)
project(SmartParking CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(parking src/Money.cpp src/Session.cpp src/PricingRule.cpp
            src/FeeCalculator.cpp src/Wallet.cpp src/ExitGate.cpp)
target_include_directories(parking PUBLIC include)

add_executable(parking_demo apps/main.cpp)
add_executable(evidence apps/evidence.cpp)
add_executable(parking_tests tests/test_parking.cpp)
target_link_libraries(parking_demo parking)
target_link_libraries(evidence parking)
target_link_libraries(parking_tests parking)

enable_testing()
add_test(NAME parking_tests COMMAND parking_tests)
