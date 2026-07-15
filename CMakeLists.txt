cmake_minimum_required(VERSION 3.16)
project(LowLatencyMatchingEngine VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler Warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -pthread)
endif()

if(WIN32)
    add_compile_definitions(_WIN32_WINNT=0x0600)
endif()

# Core Target
add_library(llme_core STATIC
    src/order_book.cpp
    src/matching_engine.cpp
    src/order_gateway.cpp
)
target_include_directories(llme_core PUBLIC include)

# Main Executable
add_executable(LowLatencyMatchingEngine src/main.cpp)
target_link_libraries(LowLatencyMatchingEngine PRIVATE llme_core)

# Tests
option(BUILD_TESTING "Build tests" ON)
if(BUILD_TESTING)
    enable_testing()
    add_executable(llme_tests
        tests/test_order.cpp
        tests/test_order_book.cpp
        tests/test_matching_engine.cpp
        tests/test_queue.cpp
        tests/test_validator.cpp
        tests/test_thread_pool.cpp
        tests/mini_gtest.cpp
    )
    target_include_directories(llme_tests PRIVATE tests)
    target_link_libraries(llme_tests PRIVATE llme_core)
    add_test(NAME RunAllTests COMMAND llme_tests)
endif()

# Benchmark
option(BUILD_BENCHMARK "Build benchmark" ON)
if(BUILD_BENCHMARK)
    add_executable(llme_benchmark benchmark/benchmark.cpp)
    target_link_libraries(llme_benchmark PRIVATE llme_core)
endif()
