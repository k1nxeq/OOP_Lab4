cmake_minimum_required(VERSION 3.22.1)
project(Lab4)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

include_directories(include)

find_package(GTest QUIET)
if(NOT GTest_FOUND)
  include(FetchContent)
  FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
  )
  FetchContent_MakeAvailable(googletest)
endif()

add_executable(lab04 src/main.cpp)

if(GTest_FOUND OR TARGET gtest)
  add_executable(tests tests/tests_for_geometry.cpp)
  target_include_directories(tests PRIVATE include)

  if(GTest_FOUND)
    target_link_libraries(tests GTest::gtest GTest::gtest_main)
  else()
    target_link_libraries(tests gtest gtest_main)
  endif()

  add_test(NAME tests COMMAND tests)
endif()