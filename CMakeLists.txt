cmake_minimum_required(VERSION 3.14)
project(LASC VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ==============================================================================
# LASC Library Target (Header-Only C++17 Library)
# ==============================================================================
add_library(lasc INTERFACE)
add_library(lasc::lasc ALIAS lasc)

target_include_directories(lasc INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/lasc>
  $<INSTALL_INTERFACE:include>
)

target_compile_features(lasc INTERFACE cxx_std_17)

# ==============================================================================
# Packaging & Installation Rules
# ==============================================================================
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
  FILES_MATCHING PATTERN "*.hpp"
)

install(TARGETS lasc
  EXPORT lascTargets
  INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT lascTargets
  FILE lascTargets.cmake
  NAMESPACE lasc::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/lasc
)

write_basic_package_version_file(
  "${CMAKE_CURRENT_BINARY_DIR}/lascConfigVersion.cmake"
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion
)

configure_package_config_file(
  "${CMAKE_CURRENT_SOURCE_DIR}/cmake/lascConfig.cmake.in"
  "${CMAKE_CURRENT_BINARY_DIR}/lascConfig.cmake"
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/lasc
)

install(FILES
  "${CMAKE_CURRENT_BINARY_DIR}/lascConfig.cmake"
  "${CMAKE_CURRENT_BINARY_DIR}/lascConfigVersion.cmake"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/lasc
)

# ==============================================================================
# CLI Executable
# ==============================================================================
add_executable(lasc_cli src/lasc_cli.cpp)
target_link_libraries(lasc_cli PRIVATE lasc::lasc)

# ==============================================================================
# Examples
# ==============================================================================
add_executable(showcase_library_usage examples/showcase_library_usage.cpp)
target_link_libraries(showcase_library_usage PRIVATE lasc::lasc)

add_executable(similarity_demo examples/similarity_demo.cpp)
target_link_libraries(similarity_demo PRIVATE lasc::lasc)

add_executable(full_pipeline_demo examples/full_pipeline_demo.cpp)
target_link_libraries(full_pipeline_demo PRIVATE lasc::lasc)

# ==============================================================================
# Test Suite & CTest Integration
# ==============================================================================
enable_testing()

add_executable(test_field_element tests/test_field_element.cpp)
target_link_libraries(test_field_element PRIVATE lasc::lasc)
add_test(NAME test_field_element COMMAND test_field_element)

add_executable(test_vector tests/test_vector.cpp)
target_link_libraries(test_vector PRIVATE lasc::lasc)
add_test(NAME test_vector COMMAND test_vector)

add_executable(test_matrix tests/test_matrix.cpp)
target_link_libraries(test_matrix PRIVATE lasc::lasc)
add_test(NAME test_matrix COMMAND test_matrix)

add_executable(test_linear_algebra tests/test_linear_algebra.cpp)
target_link_libraries(test_linear_algebra PRIVATE lasc::lasc)
add_test(NAME test_linear_algebra COMMAND test_linear_algebra)

add_executable(test_secure_computation tests/test_secure_computation.cpp)
target_link_libraries(test_secure_computation PRIVATE lasc::lasc)
add_test(NAME test_secure_computation COMMAND test_secure_computation)

add_test(NAME test_showcase COMMAND showcase_library_usage)
add_test(NAME test_similarity COMMAND similarity_demo)
add_test(NAME test_pipeline COMMAND full_pipeline_demo)
