cmake_minimum_required(VERSION 3.16)
project(lasc VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add warnings for development
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Header-only interface library
add_library(lasc INTERFACE)
target_include_directories(lasc INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

# Demo executables
add_executable(field_element_demo examples/field_element_demo.cpp)
target_link_libraries(field_element_demo PRIVATE lasc)

add_executable(vector_demo examples/vector_interactive_demo.cpp)
target_link_libraries(vector_demo PRIVATE lasc)

# Tests executable
enable_testing()
add_executable(test_field_element tests/test_field_element.cpp)
target_link_libraries(test_field_element PRIVATE lasc)
add_test(NAME test_field_element COMMAND test_field_element)

add_executable(test_vector tests/test_vector.cpp)
target_link_libraries(test_vector PRIVATE lasc)
add_test(NAME test_vector COMMAND test_vector)
