cmake_minimum_required(VERSION 3.14)
project(RungeKutta VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

option(RK_BUILD_TESTS "Build the test/example executables" ON)

# Library
add_subdirectory(rungekutta)

# Tests: each one has its own CMakeLists.txt and links against the library
if(RK_BUILD_TESTS)
    enable_testing()
    add_subdirectory(test/scalar)
    add_subdirectory(test/lorenz)
    add_subdirectory(test/pendulum)
endif()