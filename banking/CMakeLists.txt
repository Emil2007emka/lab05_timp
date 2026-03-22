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
  
  # Путь к GTest из корня проекта lab05
  set(GTEST_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../third-party/gtest)
  
  # Отключаем -Werror для сборки GTest
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-error")
  
  add_subdirectory(${GTEST_ROOT} ${CMAKE_BINARY_DIR}/gtest)
  
  # Принудительно отключаем -Werror для целей GTest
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
