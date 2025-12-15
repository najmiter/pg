#pragma once

#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace lib {
class String {
 public:
  String() = default;
  String(std::string s) : Value(s) {}
  String(const char* s) : Value(std::move(s)) {}
  String(std::string&& s) : Value(std::move(s)) {}

  auto split(char delim = ' ') -> std::vector<std::string_view> {
    std::vector<std::string_view> outputs{};

    for (auto part : Value | std::ranges::views::split(delim)) {
      // that's a bitch ass address of the character and n of chars we're gonna
      // steal
      outputs.emplace_back(&*part.begin(), std::ranges::distance(part));
    }

    return outputs;
  }

 public:
  std::string Value{};
};
}  // namespace lib