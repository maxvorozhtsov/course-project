#pragma once

#include "base_order.hpp"
#include "standard_cost_policy.hpp"
#include "trackable.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace courier
{

    class StandardOrder : public BaseOrder, public ITrackable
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
            bool isContactless = false,
            std::unique_ptr<ICostPolicy> costPolicy = std::make_unique<StandardCostPolicy>());
        StandardOrder(const StandardOrder& other);
        StandardOrder(StandardOrder&& other) noexcept;
        StandardOrder& operator=(const StandardOrder& other);
        StandardOrder& operator=(StandardOrder&& other) noexcept;
        ~StandardOrder() noexcept override;

        [[nodiscard]] int GetDeliveryDays() const override;
        [[nodiscard]] std::string GetOrderType() const override;
        [[nodiscard]] std::string Describe() const override;
        [[nodiscard]] std::unique_ptr<BaseOrder> Clone() const override;

        [[nodiscard]] std::string GetBindingInfo() const;

        [[nodiscard]] std::string GetTrackingCode() const override;
        [[nodiscard]] std::string GetTrackingStatus() const override;
        [[nodiscard]] bool IsTrackable() const override;

        [[nodiscard]] bool GetIsContactless() const
        {
            return m_isContactless;
        }

    private:
        bool m_isContactless{ false };
    };

} // namespace courier
