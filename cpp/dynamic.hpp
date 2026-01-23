#pragma once

#include <iostream>
#include <map>
#include <string>
#include <variant>
#include <vector>

struct Value;

using Array = std::vector<Value>;
using Object = std::map<std::string, Value>;

struct Value {
    using variant_t = std::variant<int8_t, int16_t, int32_t, int64_t, uint8_t,
                                   uint16_t, uint32_t, uint64_t, float, double,
                                   std::string, Array, Object>;
    variant_t data;

    Value(int8_t v) : data(v) {}
    Value(int16_t v) : data(v) {}
    Value(int32_t v) : data(v) {}
    Value(int64_t v) : data(v) {}
    Value(uint8_t v) : data(v) {}
    Value(uint16_t v) : data(v) {}
    Value(uint32_t v) : data(v) {}
    Value(uint64_t v) : data(v) {}
    Value(float v) : data(v) {}
    Value(double v) : data(v) {}
    Value(const char *s) : data(std::string(s)) {}
    Value(std::string s) : data(std::move(s)) {}
    Value(Array a) : data(std::move(a)) {}
    Value(Object o) : data(std::move(o)) {}
};

void print(const Value &v, int indent = 0) {
    std::visit(
        [&](auto &&arg) {
            using T = std::decay_t<decltype(arg)>;

            if constexpr (std::is_same_v<T, int>) {
                std::cout << arg;
            } else if constexpr (std::is_same_v<T, std::string>) {
                std::cout << '"' << arg << '"';
            } else if constexpr (std::is_same_v<T, Array>) {
                std::cout << "[ ";
                for (size_t i = 0; i < arg.size(); ++i) {
                    print(arg[i], indent + 1);
                    if (i + 1 < arg.size()) {
                        std::cout << ", ";
                    }
                }
                std::cout << " ]";
            } else if constexpr (std::is_same_v<T, Object>) {
                std::cout << "{ ";
                auto it = arg.begin();
                while (it != arg.end()) {
                    std::cout << '"' << it->first << '"' << ": ";
                    print(it->second, indent + 1);
                    if (++it != arg.end()) {
                        std::cout << ", ";
                    }
                }
                std::cout << " }";
            }
        },
        v.data);

    if (indent == 0) {
        std::cout << "\n";
    }
}
