cmake_minimum_required(VERSION 3.14)
project(MiniProjectLinearAlgebra VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Unified LASC library
add_subdirectory(lasc)

# Showcase library usage example
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/examples/showcase_library_usage.cpp")
  add_executable(showcase_library_usage examples/showcase_library_usage.cpp)
  target_link_libraries(showcase_library_usage PRIVATE lasc::lasc)
endif()

# Enable testing
enable_testing()

if(TARGET showcase_library_usage)
  add_test(NAME test_showcase_library_usage COMMAND showcase_library_usage)
endif()
