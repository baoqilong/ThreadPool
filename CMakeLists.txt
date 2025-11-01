cmake_minimum_required(VERSION 3.14)
project(ThreadPoolExample LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Library target
add_library(threadpool STATIC ThreadPool.cpp)
target_include_directories(threadpool PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Example executable
add_executable(example example/main.cpp)
target_link_libraries(example PRIVATE threadpool)

# GoogleTest (FetchContent)
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(test_threadpool tests/test_threadpool.cpp)
target_link_libraries(test_threadpool PRIVATE threadpool GTest::gtest_main)
target_include_directories(test_threadpool PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

include(GoogleTest)
gtest_discover_tests(test_threadpool)
