#include "./dynamic.hpp"

int main() {
    Value dam = Array{
        1, 2,
        Array{3, 4,
              Array{5,
                    Array{6, Array{7, Array{8, Object{{"a", "b"},
                                                      {"b", Array{1, 2}}}}}}}}};

    Value dim = Object{{"bro", 12}};

    Value boo = "we can do that?!";

    print(dam);
    print(dim);
    print(boo);
}

// g++ --std=c++23 cpp/dynamic.cpp  -o dynamic && ./dynamic | jq