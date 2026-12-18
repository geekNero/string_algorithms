#pragma once

#include <algorithm>
#include <cstddef>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace fixtures {

struct ComparisonCase {
  std::string name;
  std::string first;
  std::string second;
  int k = 0;
  std::size_t expected = 0;
};

inline std::string decode_hex(std::string_view hex) {
  if (hex == "-") {
    return {};
  }
  if (hex.size() % 2 != 0) {
    throw std::runtime_error("fixture hex must contain pairs of digits");
  }
  auto digit = [](char value) -> unsigned int {
    if (value >= '0' && value <= '9') {
      return static_cast<unsigned int>(value - '0');
    }
    if (value >= 'a' && value <= 'f') {
      return static_cast<unsigned int>(value - 'a' + 10);
    }
    throw std::runtime_error("fixture hex must use lowercase hexadecimal");
  };
  std::string result;
  for (std::size_t i = 0; i < hex.size(); i += 2) {
    result.push_back(static_cast<char>(digit(hex[i]) * 16 + digit(hex[i + 1])));
  }
  return result;
}

// TSV keeps fixtures language-independent without a parser dependency. Hex
// fields preserve whitespace, zero bytes, and bytes outside valid UTF-8.
inline std::vector<ComparisonCase> load(const std::string &path,
                                        bool with_mismatch_budget = false) {
  std::ifstream input(path);
  if (!input) {
    throw std::runtime_error("cannot open fixtures: " + path);
  }
  std::vector<ComparisonCase> cases;
  std::string line;
  while (std::getline(input, line)) {
    if (line.empty() || line.front() == '#') {
      continue;
    }
    std::istringstream row(line);
    ComparisonCase example;
    std::string first_hex, second_hex, extra;
    row >> example.name >> first_hex >> second_hex;
    if (with_mismatch_budget) {
      row >> example.k;
    }
    if (!(row >> example.expected) || (row >> extra)) {
      throw std::runtime_error("invalid fixture row: " + line);
    }
    example.first = decode_hex(first_hex);
    example.second = decode_hex(second_hex);
    if (example.k < 0 || example.expected > std::min(example.first.size(),
                                                     example.second.size())) {
      throw std::runtime_error("invalid fixture bounds: " + example.name);
    }
    cases.push_back(example);
  }
  if (cases.empty()) {
    throw std::runtime_error("no fixtures in " + path);
  }
  return cases;
}

inline void check_length(const ComparisonCase &example, std::size_t actual) {
  if (actual != example.expected) {
    throw std::runtime_error(example.name + ": expected " +
                             std::to_string(example.expected) + ", got " +
                             std::to_string(actual));
  }
}

} // namespace fixtures
