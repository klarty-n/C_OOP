cmake_minimum_required(VERSION 3.20)
project(lab4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

add_compile_options(-Wall -Wextra -Wpedantic)
option(ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
if(ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

add_library(electronics
    src/component.cpp
    src/electronics.cpp
    src/component_collection.cpp
)
target_include_directories(electronics PUBLIC src)

add_executable(lab_4 main.cpp)
target_link_libraries(lab_4 PRIVATE electronics)

include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
find_package(GTest CONFIG QUIET)
if(NOT GTest_FOUND)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_Declare(googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    )
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(lab_4_tests tests/test_electronics.cpp)
target_link_libraries(lab_4_tests PRIVATE electronics GTest::gtest_main)

include(GoogleTest)
enable_testing()
gtest_discover_tests(lab_4_tests)
