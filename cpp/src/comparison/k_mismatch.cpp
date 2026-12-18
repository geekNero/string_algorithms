#include "strings/comparison/k_mismatch.hpp"

#include <algorithm>
#include <stdexcept>

namespace strings {
namespace {

std::size_t scan_diagonal(std::string_view first, std::string_view second,
                          std::size_t first_start, std::size_t second_start,
                          std::size_t budget) {
  const std::size_t length =
      std::min(first.size() - first_start, second.size() - second_start);
  std::size_t left = 0, mismatches = 0, best_length = 0;
  for (std::size_t right = 0; right < length; ++right) {
    mismatches += first[first_start + right] != second[second_start + right];
    // Restore the invariant: the inclusive window [left, right] contains at
    // most budget mismatches. Each boundary advances only along this diagonal.
    while (mismatches > budget) {
      mismatches -= first[first_start + left] != second[second_start + left];
      ++left;
    }
    best_length = std::max(best_length, right + 1 - left);
  }
  return best_length;
}

} // namespace

std::size_t longest_common_substring_with_k_mismatches(std::string_view first,
                                                       std::string_view second,
                                                       int k) {
  if (k < 0) {
    throw std::invalid_argument("mismatch budget must be nonnegative");
  }
  if (first.empty() || second.empty()) {
    return 0;
  }
  const auto budget = static_cast<std::size_t>(k);
  const auto max_length = std::min(first.size(), second.size());
  if (budget >= max_length) {
    return max_length;
  }

  std::size_t best_length = 0;
  // Start on the first column and then the first row, skipping their shared
  // origin so every diagonal is visited exactly once.
  for (std::size_t start = 0; start < first.size(); ++start) {
    best_length =
        std::max(best_length, scan_diagonal(first, second, start, 0, budget));
  }
  for (std::size_t start = 1; start < second.size(); ++start) {
    best_length =
        std::max(best_length, scan_diagonal(first, second, 0, start, budget));
  }
  return best_length;
}

} // namespace strings
