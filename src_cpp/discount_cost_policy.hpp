#pragma once

#include "cost_policy.hpp"

namespace courier
{

    class DiscountCostPolicy final : public ICostPolicy
    {
    public:
        [[nodiscard]] std::string_view GetName() const override;
        [[nodiscard]] double CalculateCost(double baseCost,
            double cargoWeight,
            bool isFragile,
            int priority) const override;
        [[nodiscard]] std::unique_ptr<ICostPolicy> Clone() const override;
    };

} // namespace courier
