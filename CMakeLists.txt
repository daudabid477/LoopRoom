cmake_minimum_required(VERSION 3.16)
project(LoopRoom LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

# Common include directories for all targets
include_directories(
    ${CMAKE_SOURCE_DIR}/server
    ${CMAKE_SOURCE_DIR}/server/third_party
)

# Helper function to apply cross-platform networking flags (Windows Winsock + POSIX Threads)
function(configure_net_target target_name)
    target_link_libraries(${target_name} PRIVATE Threads::Threads)
    if(WIN32)
        target_compile_definitions(${target_name} PRIVATE _WIN32_WINNT=0x0A00)
        target_link_libraries(${target_name} PRIVATE ws2_32)
    endif()
endfunction()

# 1. Main Tier 2 HTTP Server
# Add storage/*.cpp, domain/*.cpp, and routes/*.cpp here as you implement them.
add_executable(looproom_server
    server/main.cpp
)
configure_net_target(looproom_server)

# 2. Data Structures Test Suite (all 12 DS items in one binary)
add_executable(test_ds
    server/tests/test_ds.cpp
)
target_link_libraries(test_ds PRIVATE Threads::Threads)

# 3. Binary Storage Round-Trip & Crash Recovery Test Suite
add_executable(test_storage
    server/tests/test_storage.cpp
)
target_link_libraries(test_storage PRIVATE Threads::Threads)

# 4. Multi-Threaded C++ Load Tester (35+ concurrent users)
add_executable(load_test
    tools/load_test.cpp
)
configure_net_target(load_test)
