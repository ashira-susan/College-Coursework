cmake_minimum_required(VERSION 3.14)
project(Cafeteria CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(cafeteria src/order.cpp src/billing.cpp src/tokens.cpp)
target_include_directories(cafeteria PUBLIC include)

add_executable(cafeteria_demo apps/main.cpp)
add_executable(load_test apps/load_test.cpp)
add_executable(define_before_use apps/define_before_use.cpp)
add_executable(cafeteria_tests tests/test_cafeteria.cpp)
target_link_libraries(cafeteria_demo cafeteria)
target_link_libraries(load_test cafeteria)
target_link_libraries(cafeteria_tests cafeteria)

enable_testing()
add_test(NAME cafeteria_tests COMMAND cafeteria_tests)
