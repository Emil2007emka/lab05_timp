cmake_minimum_required(VERSION 3.10)
project(banking)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_TESTS "Build tests" OFF)

add_library(banking STATIC Account.cpp Transaction.cpp)

target_include_directories(banking PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}
)

if(BUILD_TESTS)
  enable_testing()
  set(GTEST_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/third-party/gtest)
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-error")
  add_subdirectory(${GTEST_ROOT} ${CMAKE_BINARY_DIR}/gtest)
  if(TARGET gtest)
    target_compile_options(gtest PRIVATE -Wno-error)
  endif()
  if(TARGET gtest_main)
    target_compile_options(gtest_main PRIVATE -Wno-error)
  endif()
  add_executable(check tests/test.cpp)
  target_link_libraries(check banking gtest_main)
  target_compile_options(check PRIVATE -Wno-error)
  add_test(NAME check COMMAND check)
endif()

option(COVERALLS "Enable Coveralls" OFF)
if(COVERALLS)
  find_program(GCOV gcov)
  if(NOT GCOV)
    message(FATAL_ERROR "gcov not found")
  endif()
  add_custom_target(coveralls
    COMMAND gcovr -r ${CMAKE_SOURCE_DIR} --gcov-executable ${GCOV} --html -o coverage.html
    COMMAND gcovr -r ${CMAKE_SOURCE_DIR} --gcov-executable ${GCOV} --xml -o coverage.xml
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Generating coverage report"
  )
endif()
