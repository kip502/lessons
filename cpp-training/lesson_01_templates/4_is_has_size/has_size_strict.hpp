#pragma once

#include <type_traits>
#include <utility>

template<typename, typename = void>
struct has_size_strict : std::false_type { };

template<typename T>
struct has_size_strict<T, std::void_t<
    decltype(std::declval<T&>().size()),
    decltype(std::declval<const T&>().size())
>> : std::true_type { };