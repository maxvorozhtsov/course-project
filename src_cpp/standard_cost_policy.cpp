#include "standard_cost_policy.hpp"

namespace courier
{

    std::string_view StandardCostPolicy::GetName() const
    {
        return "Стандартный тариф";
    }

    double StandardCostPolicy::CalculateCost(double baseCost,
        double,
        bool isFragile,
        int) const
    {
        double cost = baseCost;
        if (isFragile)
        {
            cost += 300.0;
        }
        return cost;
    }

    std::unique_ptr<ICostPolicy> StandardCostPolicy::Clone() const
    {
        return std::make_unique<StandardCostPolicy>(*this);
    }

} // namespace courier
