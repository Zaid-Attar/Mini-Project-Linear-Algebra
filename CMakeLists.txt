
cmake_minimum_required(VERSION 3.16)
project(lasc VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Security-focused compiler warnings and hardening
if(MSVC)
  add_compile_options(
    /W4
    /sdl
    /GS
  )
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
    -Wformat=2
    -Wformat-security
    
  )
endif()

# --------------------------------------------------
# 2. Optional AddressSanitizer and UndefinedBehaviorSanitizer
# Enable with -DLASC_ENABLE_SANITIZERS=ON
# --------------------------------------------------
option(
  LASC_ENABLE_SANITIZERS
  "Enable AddressSanitizer and UndefinedBehaviorSanitizer"
  OFF
)

if(LASC_ENABLE_SANITIZERS)
  if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(
      -fsanitize=address,undefined
      -fno-omit-frame-pointer
    )

    add_link_options(
      -fsanitize=address,undefined
    )
  else()
    message(FATAL_ERROR
      "Sanitizers are configured only for GCC and Clang."
    )
  endif()
endif()

# --------------------------------------------------
# Header-only interface library
# --------------------------------------------------
add_library(lasc INTERFACE)

target_include_directories(lasc INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

# --------------------------------------------------
# Demo executables
# --------------------------------------------------
add_executable(field_element_demo examples/field_element_demo.cpp)
target_link_libraries(field_element_demo PRIVATE lasc)

add_executable(vector_demo examples/vector_demo.cpp)
target_link_libraries(vector_demo PRIVATE lasc)

add_executable(matrix_demo examples/matrix_demo.cpp)
target_link_libraries(matrix_demo PRIVATE lasc)

# --------------------------------------------------
# Tests
# --------------------------------------------------
enable_testing()

add_executable(test_field_element tests/test_field_element.cpp)
target_link_libraries(test_field_element PRIVATE lasc)
add_test(NAME test_field_element COMMAND test_field_element)

add_executable(test_vector tests/test_vector.cpp)
target_link_libraries(test_vector PRIVATE lasc)
add_test(NAME test_vector COMMAND test_vector)

add_executable(test_matrix tests/test_matrix.cpp)
target_link_libraries(test_matrix PRIVATE lasc)
add_test(NAME test_matrix COMMAND test_matrix)

# --------------------------------------------------
# 3. Optional Linux Release hardening
# --------------------------------------------------
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  add_compile_options(
    $<$<CONFIG:Release>:-D_FORTIFY_SOURCE=2>
    $<$<CONFIG:Release>:-fPIE>
  )

  add_link_options(
    $<$<CONFIG:Release>:-pie>
  )
endif()
