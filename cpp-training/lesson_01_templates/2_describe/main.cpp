#include <concepts>
#include <type_traits>
#include <iostream>

template<typename T>
requires std::integral<T>
void describe(T) {
    std::cout << "integral\n";
}

template<typename T>
requires std::floating_point<T>
void describe(T) {
    std::cout << "floating point\n";
}

int main() {
    describe(1);
    describe(1.1);
    // describe("s");   //выведет ошибку
}