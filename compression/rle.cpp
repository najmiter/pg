#include <array>
#include <print>
#include <string>

auto rle_compress(const std::string& input) -> std::string {
  auto current = '\0';
  auto count = 0;
  auto output = std::string{""};

  for (auto c : input) {
    if (c != current) {
      if (current) {
        output += std::to_string(count) + current;
      }
      current = c;
      count = 1;
    } else {
      count += 1;
    }
  }

  if (current) {
    output += std::to_string(count) + current;
  }
  return output;
}

auto main() -> int {
  auto string = std::string{"AAAABFFLPOOOOP"};
  auto expected = std::string{"4A1B2F1L1P4O1P"};
  auto inputs = std::array<std::pair<std::string, std::string>, 15>{
      std::make_pair("AAAABFFLPOOOOP", "4A1B2F1L1P4O1P"),
      std::make_pair("A", "1A"),
      std::make_pair("AB", "1A1B"),
      std::make_pair("AAAAAA", "6A"),
      std::make_pair("ABCDEF", "1A1B1C1D1E1F"),
      std::make_pair("AABBCC", "2A2B2C"),
      std::make_pair("AAABBAAC", "3A2B2A1C"),
      std::make_pair("ZZZZZZZZZZ", "10Z"),
      std::make_pair("WWWWWWWWWWWW", "12W"),
      std::make_pair("ABBBBCCCCDDDDDA", "1A4B4C5D1A"),
      std::make_pair("111122233", "413223"),
      std::make_pair("!!!!????", "4!4?"),
      std::make_pair("AaAaA", "1A1a1A1a1A"),
      std::make_pair("   ", "3 "),
      std::make_pair("", ""),
  };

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