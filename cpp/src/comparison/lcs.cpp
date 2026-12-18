#include "strings/comparison/lcs.hpp"

#include <algorithm>
#include <array>
#include <climits>
#include <string>
#include <utility>
#include <vector>

namespace strings {

std::size_t longest_common_subsequence_length(std::string_view first,
                                              std::string_view second) {
  static_assert(CHAR_BIT == 8, "LCS requires 8-bit bytes");
  if (first.empty() || second.empty()) {
    return 0;
  }

  std::array<bool, 256> in_first{};
  std::array<bool, 256> common{};
  for (unsigned char byte : first) {
    in_first[byte] = true;
  }
  for (unsigned char byte : second) {
    common[byte] = in_first[byte];
  }

  // A byte absent from the other input cannot participate in a common
  // subsequence. Filtering preserves the order of all remaining bytes.
  std::string shorter, longer;
  for (char byte : first) {
    if (common[static_cast<unsigned char>(byte)]) {
      shorter.push_back(byte);
    }
  }
  for (char byte : second) {
    if (common[static_cast<unsigned char>(byte)]) {
      longer.push_back(byte);
    }
  }
  if (shorter.size() > longer.size()) {
    std::swap(shorter, longer);
  }
  if (shorter.empty()) {
    return 0;
  }

  std::array<std::vector<std::size_t>, 256> occurrences;
  for (std::size_t index = 0; index < shorter.size(); ++index) {
    occurrences[static_cast<unsigned char>(shorter[index])].push_back(index);
  }

  // Entry j stores the latest possible start in shorter of a common subsequence
  // of length j+1, using the suffix of longer processed so far. A later start
  // leaves more room to prepend a byte. Store position+1 so zero means absent.
  std::vector<std::size_t> latest_starts(shorter.size(), 0);
  std::vector<std::size_t> next_starts(shorter.size(), 0);
  std::size_t best_length = 0;

  for (auto byte = longer.rbegin(); byte != longer.rend(); ++byte) {
    const auto &positions = occurrences[static_cast<unsigned char>(*byte)];
    std::size_t candidate_start = positions.back() + 1;
    const std::size_t lengths_to_update =
        best_length < shorter.size() ? best_length + 1 : best_length;

    for (std::size_t j = 0; j < lengths_to_update; ++j) {
      next_starts[j] = std::max(latest_starts[j], candidate_start);
      if (latest_starts[j] == 0) {
        break;
      }

      // Prepending this byte to an existing subsequence requires an occurrence
      // strictly before its start. Read the old state so a byte is used once.
      const auto next = std::lower_bound(positions.begin(), positions.end(),
                                         latest_starts[j] - 1);
      candidate_start = next == positions.begin() ? 0 : *(next - 1) + 1;
    }
    if (best_length < shorter.size() && next_starts[best_length] != 0) {
      ++best_length;
    }
    latest_starts.swap(next_starts);
  }
  return best_length;
}

} // namespace strings
