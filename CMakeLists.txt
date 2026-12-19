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

add_executable(Task01 Task01.cpp)
add_executable(Task02 Task02.cpp)
add_executable(Niya_package_2022 TasksNiya/Niya_package_2022.cpp)
add_executable(Niya_shrink_2024 TasksNiya/Niya_shrink_2024.cpp)

add_executable(Task01Tests Task01Test.cpp)
add_executable(Task02Tests Task02Test.cpp)

target_link_libraries(Task01Tests PRIVATE GTest::gtest_main)
target_link_libraries(Task02Tests PRIVATE GTest::gtest_main)