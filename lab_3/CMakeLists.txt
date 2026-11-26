cmake_minimum_required(VERSION 3.20)
project(lab3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

add_library(vector3d_set
    src/vector3D.cpp
    src/vector3D_set.cpp
)

target_include_directories(vector3d_set PUBLIC src)

target_compile_options(vector3d_set PRIVATE -Wall -Wextra -Wpedantic)

add_executable(lab_3 main.cpp)

target_link_libraries(lab_3 PRIVATE vector3d_set)

target_compile_options(lab_3 PRIVATE -Wall -Wextra -Wpedantic)

include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

find_package(GTest CONFIG QUIET)
if(NOT GTest_FOUND)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    )
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(lab_03_tests tests/test_vector3D_set.cpp)

target_link_libraries(lab_03_tests PRIVATE vector3d_set GTest::gtest_main)

include(GoogleTest)
enable_testing()
gtest_discover_tests(lab_03_tests)
