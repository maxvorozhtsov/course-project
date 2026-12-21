#include "delivery_zone.hpp"

namespace courier
{

    DeliveryZone::DeliveryZone() = default;

    DeliveryZone::DeliveryZone(std::string_view name, double baseRate)
        : m_name{ name.empty() ? std::string{ DEFAULT_NAME } : std::string{ name } }
        , m_baseRate{ baseRate > 0.0 ? baseRate : DEFAULT_RATE }
    {
    }

    void DeliveryZone::Rename(std::string_view newName)
    {
        if (!newName.empty())
        {
            m_name = newName;
        }
    }

    double DeliveryZone::CalculateBaseCost(double weight) const
    {
        const double effectiveWeight = weight > 0.0 ? weight : 1.0;
        return m_baseRate * effectiveWeight;
    }

} // namespace courier
