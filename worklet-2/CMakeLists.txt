cmake_minimum_required(VERSION 3.16)
project(lasc_worklet2 VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(LASC_PHASE4_TESTS "Build the GoogleTest Phase 4 suite" ON)
option(LASC_PHASE4_BENCHMARKS "Build the Google Benchmark Phase 4 suite" ON)
option(LASC_PHASE4_COVERAGE "Compile the Phase 4 suite with gcov coverage" OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()


# Worklet 2 library interface target includes both its own headers and worklet-1 dependencies.
add_library(lasc_w2 INTERFACE)
target_include_directories(lasc_w2 INTERFACE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
  ${CMAKE_CURRENT_SOURCE_DIR}/include/lasc
  ${CMAKE_CURRENT_SOURCE_DIR}/../worklet-1/include
)

# Existing rank-focused demo and test.
add_executable(rank_demo examples/rank_demo.cpp)
target_link_libraries(rank_demo PRIVATE lasc_w2)

# New linear algebra demo and test suite.
add_executable(linear_algebra_demo examples/linear_algebra_demo.cpp)
target_link_libraries(linear_algebra_demo PRIVATE lasc_w2)

enable_testing()
add_executable(test_rank tests/test_rank.cpp)
target_link_libraries(test_rank PRIVATE lasc_w2)

add_executable(test_linear_algebra tests/test_linear_algebra.cpp)
target_link_libraries(test_linear_algebra PRIVATE lasc_w2)

if(LASC_PHASE4_TESTS)
  include(FetchContent)
  FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
  )
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)

  add_executable(test_phase4 tests/test_phase4.cpp)
  target_link_libraries(test_phase4 PRIVATE lasc_w2 GTest::gtest_main)

  if(LASC_PHASE4_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(test_phase4 PRIVATE --coverage -O0 -g)
    target_link_options(test_phase4 PRIVATE --coverage)
  endif()

  include(GoogleTest)
  gtest_discover_tests(test_phase4)
endif()

if(LASC_PHASE4_BENCHMARKS)
  include(FetchContent)
  FetchContent_Declare(
    googlebenchmark
    URL https://github.com/google/benchmark/archive/refs/tags/v1.8.4.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
  )
  set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
  set(BENCHMARK_ENABLE_GTEST_TESTS OFF CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googlebenchmark)

  add_executable(phase4_benchmark benchmarks/phase4_benchmark.cpp)
  target_link_libraries(phase4_benchmark PRIVATE lasc_w2 benchmark::benchmark)
endif()