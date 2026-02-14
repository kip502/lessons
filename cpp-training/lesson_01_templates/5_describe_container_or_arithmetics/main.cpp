#include <concepts>
#include <type_traits>
#include <iterator>
#include <vector>
#include <iostream>

template<typename T>
concept HasBeginEnd =
    requires(T t) {
        std::begin(t);
        std::end(t);
    };

template<typename T>
concept Arithmetic = std::is_arithmetic_v<T>;

template<HasBeginEnd T>
void describe(T&&) {
    std::cout << "container\n";
}

template<Arithmetic T>
void describe(T) {
    std::cout << "arithmetic\n";
}

int main() {
    describe(42);
    describe(3.14);

    std::vector<int> v{1,2,3};
    describe(v);

    int arr[] = {1,2};
    describe(arr);

    // struct X{}; describe(X{});    // выдаст ошибку
}
