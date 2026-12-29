#pragma once

#include <compare>
#include <iosfwd>
#include <string>

namespace courier
{

    class Money
    {
    public:
        Money() = default;
        explicit Money(long long rubles, int kopecks = 0);

        [[nodiscard]] long long GetKopecks() const noexcept
        {
            return m_kopecks;
        }

        Money& operator+=(const Money& other) noexcept;
        Money& operator*=(long long factor) noexcept;

        [[nodiscard]] bool operator==(const Money& other) const = default;
        [[nodiscard]] auto operator<=>(const Money& other) const = default;

        friend Money operator+(Money left, const Money& right);
        friend Money operator*(Money money, long long factor);
        friend Money operator*(long long factor, Money money);
        friend std::ostream& operator<<(std::ostream& out, const Money& money);

        [[nodiscard]] std::string ToString() const;

    private:
        long long m_kopecks{ 0 };
    };

} // namespace courier
