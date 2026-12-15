cmake_minimum_required(VERSION 3.20)
project(L7 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(L7_Tests
        test.cpp
        ../L3/Word.h
        ../L3/Word.cpp
        ../L3/Dictionary.h
        ../L3/Dictionary.cpp
)

target_include_directories(L7_Tests PRIVATE ../L3)
target_link_libraries(L7_Tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(L7_Tests)