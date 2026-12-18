#include "fixtures.hpp"
#include "strings/comparison/k_mismatch.hpp"
#include "strings/comparison/lcs.hpp"

#include <chrono>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

// Consume every returned length so optimized builds retain the search calls.
volatile std::size_t result_length = 0;

template <typename Search>
void measure(const char *algorithm, const fixtures::ComparisonCase &example,
             int repetitions, Search search) {
  fixtures::check_length(example, search());
  const auto start = std::chrono::steady_clock::now();
  for (int iteration = 0; iteration < repetitions; ++iteration) {
    result_length = search();
  }
  const auto elapsed = std::chrono::steady_clock::now() - start;
  const double nanoseconds =
      std::chrono::duration<double, std::nano>(elapsed).count() / repetitions;
  std::cout << algorithm << '\t' << example.name << '\t' << example.first.size()
            << '\t' << example.second.size() << '\t' << example.k << '\t'
            << repetitions << '\t' << std::fixed << std::setprecision(1)
            << nanoseconds << '\n';
}

} // namespace

int main(int argc, char **argv) {
  try {
    int repetitions = 1000;
    if (argc > 2) {
      throw std::invalid_argument("usage: comparison_benchmark [repetitions]");
    }
    if (argc == 2) {
      std::size_t consumed = 0;
      const std::string argument = argv[1];
      repetitions = std::stoi(argument, &consumed);
      if (consumed != argument.size() || repetitions <= 0) {
        throw std::invalid_argument("repetitions must be a positive integer");
      }
    }
    const std::string data_dir = STRINGS_TESTDATA_DIR;
    const auto lcs_cases = fixtures::load(data_dir + "/lcs.tsv");
    const auto mismatch_cases =
        fixtures::load(data_dir + "/k_mismatch.tsv", true);
    std::cout
        << "algorithm\tcase\tn\tm\tk (unused for LCS)\titerations\tns/op\n";
    for (const auto &example : lcs_cases) {
      measure("lcs", example, repetitions, [&] {
        return strings::longest_common_subsequence_length(example.first,
                                                          example.second);
      });
    }
    for (const auto &example : mismatch_cases) {
      measure("k_mismatch", example, repetitions, [&] {
        return strings::longest_common_substring_with_k_mismatches(
            example.first, example.second, example.k);
      });
    }
  } catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
