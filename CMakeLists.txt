cmake_minimum_required(VERSION 3.16)
project(CpuSchedulingSimulator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Shared core + UI library so both the main app and tests link the exact same code.
add_library(cpu_sim_lib
    src/core/ProcessManager.cpp
    src/ui/CommandParser.cpp
)

target_include_directories(cpu_sim_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(cpu_sim_lib PRIVATE -Wall -Wextra -Wpedantic)

# Main console application
add_executable(cpu_sim
    src/main.cpp
)
target_link_libraries(cpu_sim PRIVATE cpu_sim_lib)

# Milestone 1 automated unit tests
enable_testing()
add_executable(test_milestone1
    tests/test_milestone1.cpp
)
target_link_libraries(test_milestone1 PRIVATE cpu_sim_lib)
add_test(NAME Milestone1Tests COMMAND test_milestone1)
