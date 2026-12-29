#include "express_cost_policy.hpp"

#include <algorithm>

namespace courier
{

    std::string_view ExpressCostPolicy::GetName() const
    {
        return "Экспресс-тариф";
    }

    double ExpressCostPolicy::CalculateCost(double baseCost,
        double,
        bool isFragile,
        int priority) const
    {
        double cost = baseCost * 1.5 + 500.0 * std::max(priority, 1);
        if (isFragile)
        {
            cost += 200.0;
        }
        return cost;
    }

    std::unique_ptr<ICostPolicy> ExpressCostPolicy::Clone() const
    {
        return std::make_unique<ExpressCostPolicy>(*this);
    }

} // namespace courier
