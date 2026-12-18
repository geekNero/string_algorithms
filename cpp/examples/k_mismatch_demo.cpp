#include "strings/comparison/k_mismatch.hpp"

#include <iostream>
#include <string_view>

int main() {
  constexpr std::string_view first = "abcdef", second = "abXdef";
  std::cout << "First: " << first << "\nSecond: " << second << '\n';
  for (int k : {0, 1, 2}) {
    std::cout << "Longest common substring length with at most " << k
              << " mismatches: "
              << strings::longest_common_substring_with_k_mismatches(first,
                                                                     second, k)
              << '\n';
  }
}
