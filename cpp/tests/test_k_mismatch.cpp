#include "fixtures.hpp"
#include "strings/comparison/k_mismatch.hpp"

#include <exception>
#include <iostream>
#include <stdexcept>
#include <string_view>

int main(int argc, char **argv) {
  try {
    if (argc != 2) {
      throw std::runtime_error("usage: test_k_mismatch <k_mismatch.tsv>");
    }
    const auto cases = fixtures::load(argv[1], true);
    for (const auto &example : cases) {
      fixtures::check_length(
          example, strings::longest_common_substring_with_k_mismatches(
                       example.first, example.second, example.k));
      fixtures::check_length(
          example, strings::longest_common_substring_with_k_mismatches(
                       example.second, example.first, example.k));
    }
    for (std::string_view input : {"", "abc"}) {
      bool rejected = false;
      try {
        strings::longest_common_substring_with_k_mismatches(input, input, -1);
      } catch (const std::invalid_argument &) {
        rejected = true;
      }
      if (!rejected) {
        throw std::runtime_error("negative mismatch budget was not rejected");
      }
    }
    std::cout << "Passed " << cases.size()
              << " k-mismatch cases and their reversals, plus invalid inputs\n";
  } catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
