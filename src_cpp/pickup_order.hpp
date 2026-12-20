#pragma once

#include "base_order.hpp"
#include "standard_cost_policy.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace courier
{

    class PickupOrder final : public BaseOrder
    {
    public:
        PickupOrder();
        PickupOrder(std::string_view deliveryAddress,
            std::string_view recipientName,
            std::string_view cargoDesc,
            double weight,
            double declaredValue,
            bool fragile,
            std::shared_ptr<DeliveryZone> zone,
            std::string_view pickupPoint,
            std::unique_ptr<ICostPolicy> costPolicy = std::make_unique<StandardCostPolicy>());
        PickupOrder(const PickupOrder& other);
        PickupOrder(PickupOrder&& other) noexcept;
        PickupOrder& operator=(const PickupOrder& other);
        PickupOrder& operator=(PickupOrder&& other) noexcept;
        ~PickupOrder() noexcept override;

        [[nodiscard]] int GetDeliveryDays() const override;
        [[nodiscard]] std::string GetOrderType() const override;
        [[nodiscard]] std::string Describe() const override;
        [[nodiscard]] std::unique_ptr<BaseOrder> Clone() const override;

        [[nodiscard]] std::string GetBindingInfo() const;
        [[nodiscard]] std::string_view GetPickupPoint() const
        {
            return m_pickupPoint;
        }

    private:
        static constexpr auto DEFAULT_PICKUP_POINT = "Пункт выдачи №1";

        std::string m_pickupPoint{ DEFAULT_PICKUP_POINT };
    };

} // namespace courier
