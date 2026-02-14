#include <string_view>
#include <optional>
#include <cstdint>
#include <cstddef>
#include <iostream>

std::optional<uint64_t> parse_mask(std::string_view s) {
    if (s.empty()) return 0ULL;

    uint64_t mask = 0;
    const size_t n = s.size();
    size_t i = 0;

    while (i < n) {
        while (i < n && s[i] == ' ') ++i;
        if (i >= n) return std::nullopt;

        size_t j = i;
        while (j < n && s[j] != ',') ++j;

        size_t t0 = i;
        size_t t1 = j;
        while (t1 > t0 && s[t1 - 1] == ' ') --t1;

        if (t0 == t1) return std::nullopt;
        unsigned value = 0;

        for (size_t p = t0; p < t1; ++p) {
            char c = s[p];
            if (c < '0' || c > '9') return std::nullopt;
            value = value * 10 + static_cast<unsigned>(c - '0');
            if (value > 64) return std::nullopt;
        }
        if (value < 1 || value > 64) return std::nullopt;
        mask |= (1ULL << (value - 1));
        i = (j < n) ? (j + 1) : j;
    }

    return mask;
}

int main() {
    std::string input;
    std::cout << "Введите строку чисел (через запятую): ";
    std::getline(std::cin, input);

    auto result = parse_mask(input);

    if (result.has_value()) {
        std::cout << "Результирующая битовая маска: " << result.value() << '\n';
    } else {
        std::cerr << "Ошибка: неверный формат ввода.\n";
    }

    return 0;
}