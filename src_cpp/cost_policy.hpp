#pragma once

#include <memory>
#include <string_view>

namespace courier
{

    class ICostPolicy
    {
    public:
        virtual ~ICostPolicy() = default;

        [[nodiscard]] virtual std::string_view GetName() const = 0;
        [[nodiscard]] virtual double CalculateCost(double baseCost,
            double cargoWeight,
            bool isFragile,
            int priority) const = 0;
        [[nodiscard]] virtual std::unique_ptr<ICostPolicy> Clone() const = 0;
    };

} // namespace courier
