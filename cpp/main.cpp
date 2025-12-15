#include <algorithm>
#include <bitset>
#include <iostream>
#include <string>

// Add two decimal numbers represented as strings
std::string addStrings(const std::string &a, const std::string &b) {
    std::string result;
    int i = (int)a.size() - 1, j = (int)b.size() - 1, carry = 0;

    while (i >= 0 || j >= 0 || carry) {
        int digit1 = i >= 0 ? (a[i--] - '0') : 0;
        int digit2 = j >= 0 ? (b[j--] - '0') : 0;
        int sum = digit1 + digit2 + carry;
        result.push_back((sum % 10) + '0');
        carry = sum / 10;
    }
    std::reverse(result.begin(), result.end());
    return result;
}

// Multiply decimal string by 2
std::string multiplyByTwo(const std::string &num) {
    std::string result;
    int carry = 0;

    for (int i = (int)num.size() - 1; i >= 0; --i) {
        int prod = (num[i] - '0') * 2 + carry;
        result.push_back((prod % 10) + '0');
        carry = prod / 10;
    }

    if (carry)
        result.push_back(carry + '0');
    std::reverse(result.begin(), result.end());
    return result;
}

// Convert std::bitset -> decimal string
template <size_t N>
std::string bitsetToDecimalString(const std::bitset<N> &bits) {
    std::string result = "0";

    // iterate from MSB to LSB
    for (int i = N - 1; i >= 0; --i) {
        result = multiplyByTwo(result);
        if (bits.test(i)) {
            result = addStrings(result, "1");
        }
    }
    return result;
}

int main() {
    // Examples
    std::bitset<16> bits1("1011");    // binary 1011 -> 11
    std::bitset<32> bits2("111111");  // binary 111111 -> 63
    std::bitset<64> bits3("100000");  // binary 100000 -> 32
    std::bitset<64> bits4("1100100"); // binary 1100100 -> 100

    std::cout << "1011 in decimal = " << bitsetToDecimalString(bits1) << "\n";
    std::cout << "111111 in decimal = " << bitsetToDecimalString(bits2) << "\n";
    std::cout << "100000 in decimal = " << bitsetToDecimalString(bits3) << "\n";
    std::cout << "1100100 in decimal = " << bitsetToDecimalString(bits4)
              << "\n";

    auto hugeBits = std::bitset<2000>(
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "1111111111111111111111111111111111111111111111111111111111111111111111"
        "111111111111111111111111111111111111111111111111111111111111");
    std::cout << "huge binary in decimal = " << bitsetToDecimalString(hugeBits)
              << "\n";

    return 0;
}
