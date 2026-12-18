add_executable(comparison_benchmark comparison_benchmark.cpp)
target_link_libraries(comparison_benchmark PRIVATE strings::algorithms)
target_include_directories(comparison_benchmark PRIVATE "${PROJECT_SOURCE_DIR}/tests")
target_compile_definitions(comparison_benchmark PRIVATE
  STRINGS_TESTDATA_DIR="${STRINGS_TESTDATA_DIR}")
strings_configure_target(comparison_benchmark)
