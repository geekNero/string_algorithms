# C++ string comparison algorithms

Requires CMake 3.20+ and a C++20 compiler. The library, tests, and benchmarks use
only the standard library. Run these commands from the repository root:

```sh
cmake -S cpp -B build/cpp -DCMAKE_BUILD_TYPE=Release
cmake --build build/cpp --parallel
ctest --test-dir build/cpp --output-on-failure
./build/cpp/examples/lcs_demo
./build/cpp/examples/k_mismatch_demo
```

Public headers are under `include/strings/comparison/`; implementations are under
`src/comparison/`. Link the CMake target `strings::algorithms` to use the library.
Tests and demos are separate executables. `compile_commands.json` is generated
in the build directory when using Makefiles or Ninja.

## API and algorithms

```cpp
#include <strings/comparison/lcs.hpp>
#include <strings/comparison/k_mismatch.hpp>

auto subsequence = strings::longest_common_subsequence_length("abc", "ac"); // 2
auto substring = strings::longest_common_substring_with_k_mismatches(
    "abcdef", "abXdef", 1); // 6
```

Both functions return lengths in bytes, preserve case and whitespace, support
embedded zero bytes, and return zero for empty inputs. They neither modify nor
retain the inputs. UTF-8 is compared as bytes, not Unicode characters.
Negative `k` throws `std::invalid_argument`, including with empty inputs.

- **LCS:** gaps are allowed. Bytes absent from the other input are filtered out,
  then occurrence lists and binary search update the latest possible start of
  each subsequence length while processing the longer filtered string backward.
  For original lengths `n, m` and filtered lengths `u <= v`, time is
  `O(n + m + u*v*log(u+1))`; auxiliary space is `O(n + m)`.
- **K-mismatch:** compares contiguous substrings with at most `k` substitutions;
  insertions and deletions are not allowed. A sliding window scans each alignment
  diagonal once. Time is `O(n*m)` for nonempty inputs; auxiliary space is `O(1)`.

The functions return lengths, not reconstructed subsequences or match positions.

## Tests and sanitizers

Tests load the shared [fixtures](../testdata/README.md), check both input orders,
and cover invalid mismatch budgets. Checks also run in Release builds.
For address and undefined-behavior checks with Clang or GCC:

```sh
cmake -S cpp -B build/cpp-sanitize -DCMAKE_BUILD_TYPE=Debug -DSTRINGS_ENABLE_SANITIZERS=ON
cmake --build build/cpp-sanitize --parallel
ctest --test-dir build/cpp-sanitize --output-on-failure
```

## Benchmarks

```sh
cmake -S cpp -B build/cpp -DCMAKE_BUILD_TYPE=Release -DSTRINGS_BUILD_BENCHMARKS=ON
cmake --build build/cpp --parallel
./build/cpp/benchmarks/comparison_benchmark
```

The optional argument sets repetitions per case (default `1000`):
`./build/cpp/benchmarks/comparison_benchmark 10000`.
Each row reports input lengths, the mismatch budget, iterations, and average
`ns/op` for a complete call, including allocations. Fixture loading, validation,
and printing are outside timing. Allocation counts are not measured.
Use the same Release build, case, and machine to compare changes; increase
repetitions or rerun to assess timing variation. The algorithms solve different
problems, so their times are not competing implementations of one operation.

Build options: `BUILD_TESTING` and `STRINGS_BUILD_EXAMPLES` default to `ON`;
`STRINGS_BUILD_BENCHMARKS` and `STRINGS_ENABLE_SANITIZERS` default to `OFF`.
