#include "strings/comparison/lcs.hpp"

#include <iostream>
#include <string_view>

int main() {
  constexpr std::string_view first = "ABCBDAB", second = "BDCABA";
  std::cout << "First: " << first << "\nSecond: " << second
            << "\nLongest common subsequence length: "
            << strings::longest_common_subsequence_length(first, second)
            << "\nOne such subsequence is BCBA; gaps are allowed.\n";
}
