cmake_minimum_required(VERSION 3.14)
project(lasc VERSION 1.0.0 LANGUAGES CXX)

# Standard C++17 Header-Only Library
add_library(lasc INTERFACE)
add_library(lasc::lasc ALIAS lasc)

target_include_directories(lasc INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>
    $<INSTALL_INTERFACE:include>
)

target_compile_features(lasc INTERFACE cxx_std_17)

# Installation rules for standard C++ packaging
include(GNUInstallDirs)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/lasc
    FILES_MATCHING PATTERN "*.hpp"
)

install(TARGETS lasc
    EXPORT lascTargets
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)
