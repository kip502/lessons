#include <vector>
#include <iostream>

#include "has_size.hpp"
#include "has_size_strict.hpp"

int main() {
    std::cout << "std::vector<int>, обычная проверка: " << has_size<std::vector<int>>::value << '\n';
    std::cout << "std::vector<int>, строгая проверка: " << has_size_strict<std::vector<int>>::value << '\n';
    std::cout << "int: " << has_size<int>::value << '\n';

    return 0;
}