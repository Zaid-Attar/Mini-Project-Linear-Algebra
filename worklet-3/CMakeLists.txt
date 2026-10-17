cmake_minimum_required(VERSION 3.14)
project(worklet3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(WORKLET1_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../worklet-1/include")
set(WORKLET1_SUBDIR_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../worklet-1/include/lasc")
set(WORKLET2_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../worklet-2/include")
set(WORKLET2_SUBDIR_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../worklet-2/include/lasc")
set(WORKLET3_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include/lasc")
set(COMMON_INCLUDE_DIR   "${CMAKE_CURRENT_SOURCE_DIR}/../include/lasc")

macro(add_worklet3_target target_name source_file)
  add_executable(${target_name} ${source_file})
  target_include_directories(${target_name} PRIVATE
      "${WORKLET3_INCLUDE_DIR}"
      "${WORKLET2_INCLUDE_DIR}"
      "${WORKLET2_SUBDIR_INCLUDE_DIR}"
      "${WORKLET1_INCLUDE_DIR}"
      "${WORKLET1_SUBDIR_INCLUDE_DIR}"
      "${COMMON_INCLUDE_DIR}")
endmacro()

add_worklet3_target(test_secret_sharing tests/test_secret_sharing.cpp)
add_worklet3_target(test_secure_addition tests/test_secure_addition.cpp)
add_worklet3_target(test_beaver_triple tests/test_beaver_triple.cpp)
add_worklet3_target(test_private_inner_product tests/test_private_inner_product.cpp)
add_worklet3_target(test_private_matrix_product tests/test_private_matrix_product.cpp)
add_worklet3_target(test_verification tests/test_verification.cpp)
add_worklet3_target(test_all_w3_cases tests/test_all_w3_cases.cpp)

add_worklet3_target(similarity_demo examples/similarity_demo.cpp)
add_worklet3_target(full_pipeline_demo examples/full_pipeline_demo.cpp)

enable_testing()
add_test(NAME test_secret_sharing COMMAND test_secret_sharing)
add_test(NAME test_secure_addition COMMAND test_secure_addition)
add_test(NAME test_beaver_triple COMMAND test_beaver_triple)
add_test(NAME test_private_inner_product COMMAND test_private_inner_product)
add_test(NAME test_private_matrix_product COMMAND test_private_matrix_product)
add_test(NAME test_verification COMMAND test_verification)
add_test(NAME test_all_w3_cases COMMAND test_all_w3_cases)
