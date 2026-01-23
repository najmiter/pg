#include <algorithm>
#include <array>
#include <cassert>
#include <print>
#include <string>

#include "../lib/string.hpp"

auto rle_compress(const std::string& input) -> std::string {
  auto current = '\0';
  auto count = 0;
  auto output = std::string{""};

  for (auto c : input) {
    if (c != current) {
      if (current) {
        output += std::format("{}:{}", std::to_string(count), current);
      }
      current = c;
      count = 1;
    } else {
      count += 1;
    }
  }

  if (current) {
    output += std::format("{}:{}", std::to_string(count), current);
  }
  return output;
}

auto rle_decompress(const std::string& input) -> std::string {
  auto output = std::string{};
  auto parts = lib::String(input).split(':');

  for (auto i = 0; i < (int)parts.size() - 1; i += 1) {
    auto adjustment = i ? 1 : 0;
    // the count
    auto n = std::stoi(parts[i].substr(0 + adjustment, 1).data());
    // the 4
    output += std::string(n, parts[i + 1].at(0));
  }

  return output;
}

auto test_compression(const auto& inputs) -> void {
  auto passed_count = 0;

  for (auto nth = 1; const auto& [input, expected] : inputs) {
    auto passed = rle_compress(input) == expected;
    std::println("test #{} :> {}", nth++, passed ? "PASSED" : "FAILED");
    if (passed) {
      passed_count++;
    }
    if (!passed) {
      std::println("{}, {}", rle_compress(input), expected);
    }
    // std::println("output:   {}", rle_compress(input.first));
    // std::println("expected: {}", input.second);
  }

  std::println("TOTAL = {}\nPASSED = {}", inputs.size(), passed_count);
}

auto test_decompression(const auto& inputs) -> void {
  auto passed_count = 0;

  for (auto nth = 1; const auto& [expected, input] : inputs) {
    auto passed = rle_decompress(input) == expected;
    std::println("test #{} :> {}", nth++, passed ? "PASSED" : "FAILED");
    if (passed) {
      passed_count++;
    }
    if (!passed) {
      std::println("{}, {}", rle_decompress(input), expected);
    }
    // std::println("output:   {}", rle_compress(input.first));
    // std::println("expected: {}", input.second);
  }

  std::println("TOTAL = {}\nPASSED = {}", inputs.size(), passed_count);
}

auto main() -> int {
  //   auto string2 = lib::String("test string");
  //   std::println("{}, {}", string2.Value.size(), string2.split(' '));
  //   return 0;

  auto inputs = std::array<std::pair<std::string, std::string>, 15>{
      std::make_pair("AAAABFFLPOOOOP", "4:A1:B2:F1:L1:P4:O1:P"),
      std::make_pair("A", "1:A"),
      std::make_pair("AB", "1:A1:B"),
      std::make_pair("AAAAAA", "6:A"),
      std::make_pair("ABCDEF", "1:A1:B1:C1:D1:E1:F"),
      std::make_pair("AABBCC", "2:A2:B2:C"),
      std::make_pair("AAABBAAC", "3:A2:B2:A1:C"),
      std::make_pair("ZZZZZZZZZZ", "10:Z"),
      std::make_pair("WWWWWWWWWWWW", "12:W"),
      std::make_pair("ABBBBCCCCDDDDDA", "1:A4:B4:C5:D1:A"),
      std::make_pair("111122233", "4:13:22:3"),
      std::make_pair("!!!!????", "4:!4:?"),
      std::make_pair("AaAaA", "1:A1:a1:A1:a1:A"),
      std::make_pair("   ", "3: "),
      std::make_pair("", ""),
  };

  test_compression(inputs);
  test_decompression(inputs);
}