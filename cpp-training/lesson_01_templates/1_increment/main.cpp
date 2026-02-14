#include <concepts>
#include <type_traits>
#include <iostream>

template<class T>
concept IntegralType = std::integral<T>;

template<IntegralType T>
constexpr T increment (T x) noexcept {
       return x + 1;
}

int main() {
     static_assert(IntegralType<int>);
     static_assert(!IntegralType<float>);

     int i = 5524;
     long l = 400096787L;

     std::cout << increment(i) <<'\n';
     std::cout << increment(l) << '\n';
     //std::cout << increment(3.14f) << '\n'; //выведет ошибку
}
