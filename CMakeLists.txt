cmake_minimum_required(VERSION 3.25)
project(Learning)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)

FetchContent_MakeAvailable(googletest)

add_executable(Learning Task1.cpp)

add_executable(LearningTests Task1Test.cpp)

target_link_libraries(LearningTests PRIVATE GTest::gtest_main)