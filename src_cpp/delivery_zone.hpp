#pragma once

#include <compare>
#include <string>
#include <string_view>

namespace courier
{

    class DeliveryZone
    {
    public:
        DeliveryZone();
        DeliveryZone(std::string_view name, double baseRate);

        DeliveryZone(const DeliveryZone&) = default;
        DeliveryZone(DeliveryZone&&) noexcept = default;
        DeliveryZone& operator=(const DeliveryZone&) = default;
        DeliveryZone& operator=(DeliveryZone&&) noexcept = default;
        ~DeliveryZone() = default;

        void Rename(std::string_view newName);

        [[nodiscard]] double CalculateBaseCost(double weight) const;

        [[nodiscard]] std::string_view GetName() const
        {
            return m_name;
        }

        [[nodiscard]] double GetBaseRate() const
        {
            return m_baseRate;
        }

        [[nodiscard]] bool operator==(const DeliveryZone& other) const = default;
        [[nodiscard]] auto operator<=>(const DeliveryZone& other) const = default;

    private:
        static constexpr auto DEFAULT_NAME = "Стандартная зона";
        static constexpr double DEFAULT_RATE = 100.0;

        std::string m_name{ DEFAULT_NAME };
        double m_baseRate{ DEFAULT_RATE };
    };

} // namespace courier
