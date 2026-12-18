#pragma once

#include <cstddef>
#include <string_view>

namespace strings {

// Return the maximum length of two contiguous substrings differing at at most k
// byte positions. Only substitutions count; insertions and deletions are not
// allowed. Comparisons are case-sensitive and include embedded zero bytes.
// Negative k throws std::invalid_argument, even for empty inputs. Otherwise,
// empty inputs return zero. Inputs are neither modified nor retained.
// Time: O(n*m) for nonempty inputs; auxiliary space: O(1).
std::size_t longest_common_substring_with_k_mismatches(std::string_view first,
                                                       std::string_view second,
                                                       int k);

} // namespace strings
