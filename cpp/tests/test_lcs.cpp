#include "fixtures.hpp"
#include "strings/comparison/lcs.hpp"

#include <exception>
#include <iostream>
#include <stdexcept>

int main(int argc, char **argv) {
  try {
    if (argc != 2) {
      throw std::runtime_error("usage: test_lcs <lcs.tsv>");
    }
    const auto cases = fixtures::load(argv[1]);
    for (const auto &example : cases) {
      fixtures::check_length(
          example, strings::longest_common_subsequence_length(example.first,
                                                              example.second));
      fixtures::check_length(
          example, strings::longest_common_subsequence_length(example.second,
                                                              example.first));
    }
    std::cout << "Passed " << cases.size()
              << " LCS cases and their reversals\n";
  } catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
