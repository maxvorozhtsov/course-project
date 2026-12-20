#pragma once

#include "base_order.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace courier
{

    class StandardOrder : public BaseOrder
    {
    public:
        StandardOrder();
        StandardOrder(std::string_view deliveryAddress,
            std::string_view recipientName,
            std::string_view cargoDesc,
            double weight,
            double declaredValue,
            bool fragile,
            std::shared_ptr<DeliveryZone> zone,
            bool isContactless = false);
        StandardOrder(const StandardOrder& other);
        StandardOrder(StandardOrder&& other) noexcept;
        StandardOrder& operator=(const StandardOrder& other);
        StandardOrder& operator=(StandardOrder&& other) noexcept;
        ~StandardOrder() override;

        [[nodiscard]] double CalculateDeliveryCost() const override;
        [[nodiscard]] int GetDeliveryDays() const override;
        [[nodiscard]] std::string GetOrderType() const override;
        [[nodiscard]] std::string Describe() const override;
        [[nodiscard]] std::unique_ptr<BaseOrder> Clone() const override;

        [[nodiscard]] bool GetIsContactless() const
        {
            return m_isContactless;
        }

    private:
        bool m_isContactless{ false };
    };

} // namespace courier
