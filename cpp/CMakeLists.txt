cmake_minimum_required(VERSION 3.20)
project(strings_cpp LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(STRINGS_BUILD_EXAMPLES "Build fixed-input demos" ON)
option(STRINGS_BUILD_BENCHMARKS "Build comparison benchmarks" OFF)
option(STRINGS_ENABLE_SANITIZERS "Enable address and undefined behavior checks" OFF)

function(strings_configure_target target)
  target_compile_features(${target} PUBLIC cxx_std_20)
  if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
  endif()
  if(STRINGS_ENABLE_SANITIZERS)
    if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
      message(FATAL_ERROR "Sanitizers require Clang or GCC")
    endif()
    target_compile_options(${target} PRIVATE
      -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(${target} PUBLIC -fsanitize=address,undefined)
  endif()
endfunction()

add_library(strings_algorithms STATIC
  src/comparison/lcs.cpp
  src/comparison/k_mismatch.cpp)
add_library(strings::algorithms ALIAS strings_algorithms)
target_include_directories(strings_algorithms PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
strings_configure_target(strings_algorithms)

# Tests and benchmarks share fixtures from the repository, independent of cwd.
set(STRINGS_TESTDATA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../testdata")
include(CTest)
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()
if(STRINGS_BUILD_EXAMPLES)
  add_subdirectory(examples)
endif()
if(STRINGS_BUILD_BENCHMARKS)
  add_subdirectory(benchmarks)
endif()
