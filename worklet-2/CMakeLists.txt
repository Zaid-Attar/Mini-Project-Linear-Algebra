cmake_minimum_required(VERSION 3.16)
project(lasc_worklet2 VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Your headers + worklet-1 headers (FieldElement, Matrix)
add_library(lasc_w2 INTERFACE)
target_include_directories(lasc_w2 INTERFACE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
  ${CMAKE_CURRENT_SOURCE_DIR}/../worklet-1/include
)

add_executable(rank_demo examples/rank_demo.cpp)
target_link_libraries(rank_demo PRIVATE lasc_w2)

enable_testing()
add_executable(test_rank tests/test_rank.cpp)
target_link_libraries(test_rank PRIVATE lasc_w2)
add_test(NAME test_rank COMMAND test_rank)