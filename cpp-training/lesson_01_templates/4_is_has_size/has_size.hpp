#pragma once

#include <type_traits>
#include <utility>

template<typename, typename = void>
struct has_size {
    using type = std::false_type;
    static constexpr bool value = false;
};

template<typename T>
struct has_size<T, std::void_t<decltype(std::declval<T&>().size())>> {
    using type = std::true_type;
    static constexpr bool value = true;
};