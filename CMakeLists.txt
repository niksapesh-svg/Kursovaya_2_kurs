cmake_minimum_required(VERSION 3.14)
project(HashTableProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(hash_table_lib INTERFACE)
target_include_directories(hash_table_lib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(run_tests tests/hash_table_tests.cpp)
target_link_libraries(run_tests PRIVATE hash_table_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(run_tests)

add_executable(run_benchmark benchmarks/benchmark.cpp)
target_link_libraries(run_benchmark PRIVATE hash_table_lib)