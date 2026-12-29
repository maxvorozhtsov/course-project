#pragma once

#include <concepts>
#include <stdexcept>
#include <type_traits>

namespace courier
{

    template <typename T>
    concept Numeric = std::integral<T> || std::floating_point<T>;

    template <Numeric T>
    [[nodiscard]] double Percent(T part, T whole)
    {
        if (whole == T{ 0 })
        {
            throw std::invalid_argument{ "Percent: целое не может быть нулём." };
        }
        return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
    }

} // namespace courier
