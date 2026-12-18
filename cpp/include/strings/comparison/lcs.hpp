#pragma once

#include <cstddef>
#include <string_view>

namespace strings {

// Return the longest common subsequence length; gaps are allowed in either
// input. Comparisons are case-sensitive bytes, including embedded zero bytes.
// Empty inputs return zero. Inputs are neither modified nor retained.
// After filtering bytes absent from the other input, let u <= v be the
// remaining lengths. Time: O(n + m + u*v*log(u+1)); auxiliary space: O(n + m).
std::size_t longest_common_subsequence_length(std::string_view first,
                                              std::string_view second);

} // namespace strings
