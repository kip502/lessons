#include <concepts>
#include <type_traits>
#include <iostream>

template<typename T>
requires std::is_pointer_v<T>
void print_ptr(T x) {
    std::cout << x << '\n';
}

int main() {
    int v = 42;
    int *p = &v;

    print_ptr(p);
    // print_ptr(v);
}
