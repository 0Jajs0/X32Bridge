cmake_minimum_required(VERSION 3.20)
project(X32Bridge VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(X32BRIDGE_BUILD_TESTS "Build X32 Bridge tests" ON)

add_library(x32bridge_core
    src/core/protocol.cpp
    src/network/udp_sender.cpp
    src/network/network_worker.cpp
    src/audio/unavailable_capture.cpp
)

target_include_directories(x32bridge_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(x32bridge_core PUBLIC cxx_std_20)

if(WIN32)
    target_link_libraries(x32bridge_core PUBLIC ws2_32)
endif()

add_executable(x32bridge
    src/app/main.cpp
)

target_link_libraries(x32bridge PRIVATE x32bridge_core)

if(X32BRIDGE_BUILD_TESTS)
    enable_testing()

    add_executable(protocol_tests tests/protocol_tests.cpp)
    target_link_libraries(protocol_tests PRIVATE x32bridge_core)
    add_test(NAME protocol_tests COMMAND protocol_tests)

    add_executable(ring_buffer_tests tests/ring_buffer_tests.cpp)
    target_link_libraries(ring_buffer_tests PRIVATE x32bridge_core)
    add_test(NAME ring_buffer_tests COMMAND ring_buffer_tests)
endif()
