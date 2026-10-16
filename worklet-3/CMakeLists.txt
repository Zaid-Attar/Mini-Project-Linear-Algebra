cmake_minimum_required(VERSION 3.14)
project(worklet3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Worklet 3 reuses Worklet 1's FieldElement implementation.
set(WORKLET1_INCLUDE_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/../worklet-1/include/lasc")

add_executable(test_secret_sharing tests/test_secret_sharing.cpp)
target_include_directories(test_secret_sharing PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include/lasc"
    "${WORKLET1_INCLUDE_DIR}")

add_executable(test_secure_addition tests/test_secure_addition.cpp)
target_include_directories(test_secure_addition PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include/lasc"
    "${WORKLET1_INCLUDE_DIR}")

enable_testing()
add_test(NAME test_secret_sharing COMMAND test_secret_sharing)
add_test(NAME test_secure_addition COMMAND test_secure_addition)
