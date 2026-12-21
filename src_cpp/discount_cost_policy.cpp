#include "discount_cost_policy.hpp"

namespace courier
{

    std::string_view DiscountCostPolicy::GetName() const
    {
        return "Льготный тариф (-20%)";
    }

    double DiscountCostPolicy::CalculateCost(double baseCost,
        double,
        bool,
        int) const
    {
        return baseCost * 0.8;
    }

    std::unique_ptr<ICostPolicy> DiscountCostPolicy::Clone() const
    {
        return std::make_unique<DiscountCostPolicy>(*this);
    }

} // namespace courier
