#include "money.hpp"

#include <iomanip>
#include <ostream>
#include <sstream>

namespace courier
{

    Money::Money(long long rubles, int kopecks)
        : m_kopecks{ rubles * 100 + kopecks }
    {
    }

    Money& Money::operator+=(const Money& other) noexcept
    {
        m_kopecks += other.m_kopecks;
        return *this;
    }

    Money& Money::operator*=(long long factor) noexcept
    {
        m_kopecks *= factor;
        return *this;
    }

    Money operator+(Money left, const Money& right)
    {
        left += right;
        return left;
    }

    Money operator*(Money money, long long factor)
    {
        money *= factor;
        return money;
    }

    Money operator*(long long factor, Money money)
    {
        money *= factor;
        return money;
    }

    std::ostream& operator<<(std::ostream& out, const Money& money)
    {
        const long long rubles = money.m_kopecks / 100;
        const long long kopecks = money.m_kopecks % 100;
        out << rubles << ',' << std::setw(2) << std::setfill('0') << kopecks
            << std::setfill(' ') << " руб.";
        return out;
    }

    std::string Money::ToString() const
    {
        std::ostringstream out;
        out << *this;
        return out.str();
    }

} // namespace courier
