#pragma once

#include "base_order.hpp"
#include "express_cost_policy.hpp"
#include "trackable.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace courier
{

    class ExpressOrder final : public BaseOrder, public ITrackable
    {
    public:
        ExpressOrder();
        ExpressOrder(std::string_view deliveryAddress,
            std::string_view recipientName,
            std::string_view cargoDesc,
            double weight,
            double declaredValue,
            bool fragile,
            std::shared_ptr<DeliveryZone> zone,
            int priority = 1,
            std::unique_ptr<ICostPolicy> costPolicy = std::make_unique<ExpressCostPolicy>());
        ExpressOrder(const ExpressOrder& other);
        ExpressOrder(ExpressOrder&& other) noexcept;
        ExpressOrder& operator=(const ExpressOrder& other);
        ExpressOrder& operator=(ExpressOrder&& other) noexcept;
        ~ExpressOrder() noexcept override;

        [[nodiscard]] int GetDeliveryDays() const override;
        [[nodiscard]] std::string GetOrderType() const override;
        [[nodiscard]] std::string Describe() const override;
        [[nodiscard]] std::unique_ptr<BaseOrder> Clone() const override;

        [[nodiscard]] std::string GetBindingInfo() const;

        [[nodiscard]] std::string GetTrackingCode() const override;
        [[nodiscard]] std::string GetTrackingStatus() const override;
        [[nodiscard]] bool IsTrackable() const override;

        [[nodiscard]] int GetPriority() const
        {
            return m_priority;
        }

    protected:
        [[nodiscard]] int GetPriorityLevel() const override;

    private:
        static constexpr int MIN_PRIORITY = 1;
        static constexpr int MAX_PRIORITY = 3;

        int m_priority{ MIN_PRIORITY };

        static int NormalizePriority(int priority);
    };

} // namespace courier
