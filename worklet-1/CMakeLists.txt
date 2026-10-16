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

option(LASC_BUILD_TESTS "Build tests" ON)
option(LASC_BUILD_EXAMPLES "Build examples" ON)

if(LASC_BUILD_TESTS)
  enable_testing()

  function(lasc_add_test name labels)
    add_executable(${name} tests/${name}.cpp)
    target_link_libraries(${name} PRIVATE lasc)
    target_include_directories(${name} PRIVATE tests)
    target_compile_options(${name} PRIVATE -Wall -Wextra -Wpedantic)
    add_test(NAME ${name} COMMAND ${name})
    set_tests_properties(${name} PROPERTIES LABELS "${labels}" TIMEOUT 300)
  endfunction()

  lasc_add_test(test_field_element "unit")
  lasc_add_test(test_field_laws "unit")
  lasc_add_test(test_field_element_large "large")
  lasc_add_test(test_vector "unit")
  lasc_add_test(test_vector_large "large")
  lasc_add_test(test_matrix "unit")
  lasc_add_test(test_matrix_large "large")
  lasc_add_test(test_interop "unit")

  # ODR Test (two translation units)
  add_executable(odr_test tests/odr/odr_a.cpp tests/odr/odr_b.cpp)
  target_link_libraries(odr_test PRIVATE lasc)
  target_compile_options(odr_test PRIVATE -Wall -Wextra -Wpedantic)
  add_test(NAME odr_test COMMAND odr_test)
  set_tests_properties(odr_test PROPERTIES LABELS "unit" TIMEOUT 300)
endif()

if(LASC_BUILD_EXAMPLES)
  function(lasc_add_example name)
    add_executable(${name} examples/${name}.cpp)
    target_link_libraries(${name} PRIVATE lasc)
    target_include_directories(${name} PRIVATE examples tests)
    target_compile_options(${name} PRIVATE -Wall -Wextra -Wpedantic)
    add_test(NAME ${name} COMMAND ${name})
    set_tests_properties(${name} PROPERTIES LABELS "demo" TIMEOUT 300)
  endfunction()

  lasc_add_example(field_element_demo)
  lasc_add_example(vector_demo)
  lasc_add_example(matrix_demo)
  lasc_add_example(large_prime_demo)
  lasc_add_example(float_vs_field_demo)
  lasc_add_example(scaling_demo)
  lasc_add_example(pipeline_demo)
endif()
