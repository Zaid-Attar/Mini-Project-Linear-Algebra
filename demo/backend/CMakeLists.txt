cmake_minimum_required(VERSION 3.14)
project(LascDemoBackend VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

set(DEMO_INCLUDE_DIRS
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/config
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
    ${CMAKE_CURRENT_SOURCE_DIR}/../../lasc
)

set(DEMO_LIB_SOURCES
    src/routes.cpp
    src/session_service.cpp
    src/bank_service.cpp
    src/analysis_service.cpp
    src/protocol_service.cpp
    src/lasc_service.cpp
    src/feature_engineering.cpp
    src/session_store.cpp
    src/csv_parser.cpp
    src/json_parser.cpp
    src/upload_service.cpp
)

# 1. Main HTTP REST Server
add_executable(lasc_demo_backend
    src/main.cpp
    ${DEMO_LIB_SOURCES}
)

target_include_directories(lasc_demo_backend PRIVATE ${DEMO_INCLUDE_DIRS})
target_link_libraries(lasc_demo_backend PRIVATE Threads::Threads)

# 2. Automated Test Suite
add_executable(lasc_demo_tests
    tests/test_runner.cpp
    tests/feature_engineering_tests.cpp
    tests/lasc_integration_tests.cpp
    tests/upload_tests.cpp
    tests/session_api_tests.cpp
    ${DEMO_LIB_SOURCES}
)

target_include_directories(lasc_demo_tests PRIVATE ${DEMO_INCLUDE_DIRS})
target_link_libraries(lasc_demo_tests PRIVATE Threads::Threads)

enable_testing()
add_test(NAME backend_tests COMMAND lasc_demo_tests)
