cmake_minimum_required(VERSION 3.25)
project(logging_library LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # for the editor

option(ENABLE_TSAN "Build with ThreadSanitizer" OFF)
if(ENABLE_TSAN)
  add_compile_options(-fsanitize=thread -g)
  add_link_options(-fsanitize=thread)
endif()

find_package(Threads REQUIRED)

add_library(logging INTERFACE)
target_include_directories(logging INTERFACE include)
target_compile_options(logging INTERFACE -Wall -Wextra -Wpedantic)
target_link_libraries(logging INTERFACE Threads::Threads)

add_executable(demo apps/demo.cpp)
target_link_libraries(demo PRIVATE logging)

include(CTest)
if(BUILD_TESTING)
  include(FetchContent)
  # The newest commit of GoogleTest's main branch.
  FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG main
    GIT_SHALLOW TRUE)
  set(INSTALL_GTEST OFF)
  set(BUILD_GMOCK OFF)
  FetchContent_MakeAvailable(googletest)
  include(GoogleTest)

  add_executable(tests test/formatter_test.cpp test/stream_sink_test.cpp
                       test/file_sink_test.cpp test/logger_test.cpp)
  target_link_libraries(tests PRIVATE logging GTest::gtest_main)
  gtest_discover_tests(
    tests
    PROPERTIES
    TIMEOUT 10)
endif()
