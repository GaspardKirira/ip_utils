cmake_minimum_required(VERSION 3.20)
project(ip_utils LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(ip_utils INTERFACE)
add_library(ip_utils::ip_utils ALIAS ip_utils)

target_include_directories(ip_utils INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

if (MSVC)
  target_compile_options(ip_utils INTERFACE /W4 /permissive-)
else()
  target_compile_options(ip_utils INTERFACE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
enable_testing()

add_executable(ip_utils_basic_test tests/test_basic.cpp)
target_link_libraries(ip_utils_basic_test PRIVATE ip_utils::ip_utils)
add_test(NAME ip_utils.basic COMMAND ip_utils_basic_test)
