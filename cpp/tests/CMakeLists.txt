foreach(algorithm IN ITEMS lcs k_mismatch)
  add_executable(test_${algorithm} test_${algorithm}.cpp)
  target_link_libraries(test_${algorithm} PRIVATE strings::algorithms)
  strings_configure_target(test_${algorithm})
  add_test(NAME ${algorithm}
    COMMAND test_${algorithm} "${STRINGS_TESTDATA_DIR}/${algorithm}.tsv")
endforeach()
