#pragma once

#include "cargo.hpp"
#include "cost_policy.hpp"
#include "courier.hpp"
#include "delivery_zone.hpp"

#include <cstdint>
#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>

namespace courier
{

    class OrderTracker;

    class BaseOrder
    {
    public:
        using IdType = std::uint32_t;

        enum class Status
        {
            eAccepted,
            eAssigned,
            eInTransit,
            eDelivered
        };

        virtual ~BaseOrder() noexcept;

        void AssignCourier(const std::shared_ptr<Courier>& courier);
        void StartDelivery();
        void CompleteDelivery(bool recipientConfirmed);
        void RaiseCargoValue(double newValue);
        void RenameZone(std::string_view newName);
        void RegisterWith(OrderTracker& tracker) const;
        void PrintOrderDetails() const;
        void SetCostPolicy(std::unique_ptr<ICostPolicy> policy);

        [[nodiscard]] std::string GetBindingInfo() const;
        [[nodiscard]] double CalculateDeliveryCost() const;
        [[nodiscard]] virtual int GetDeliveryDays() const = 0;
        [[nodiscard]] virtual std::string GetOrderType() const = 0;
        [[nodiscard]] virtual std::string Describe() const;
        [[nodiscard]] virtual std::unique_ptr<BaseOrder> Clone() const = 0;
        [[nodiscard]] std::string GetCostPolicyName() const;

        [[nodiscard]] bool GetIsFragile() const
        {
            return m_cargo.GetIsFragile();
        }

        [[nodiscard]] IdType GetOrderId() const
        {
            return m_orderId;
        }

        [[nodiscard]] std::string_view GetDeliveryAddress() const
        {
            return m_deliveryAddress;
        }

        [[nodiscard]] std::string_view GetRecipientName() const
        {
            return m_recipientName;
        }

        [[nodiscard]] std::string_view GetZoneName() const
        {
            return m_zone ? m_zone->GetName() : std::string_view{};
        }

        [[nodiscard]] std::string_view GetStatusStr() const;

        [[nodiscard]] static IdType GetLastOrderId()
        {
            return s_lastOrderId;
        }

        [[nodiscard]] static std::uint32_t GetCreatedCount()
        {
            return s_createdCount;
        }

    protected:
        explicit BaseOrder(std::unique_ptr<ICostPolicy> costPolicy = nullptr);
        BaseOrder(std::string_view deliveryAddress,
            std::string_view recipientName,
            std::string_view cargoDesc,
            double weight,
            double declaredValue,
            bool fragile,
            std::shared_ptr<DeliveryZone> zone,
            std::unique_ptr<ICostPolicy> costPolicy = nullptr);
        BaseOrder(const BaseOrder& other);
        BaseOrder(BaseOrder&& other) noexcept;
        BaseOrder& operator=(const BaseOrder& other);
        BaseOrder& operator=(BaseOrder&& other) noexcept;

        [[nodiscard]] std::string Header() const;
        [[nodiscard]] std::string CargoSummary() const;
        [[nodiscard]] std::shared_ptr<DeliveryZone> CloneZone() const;
        void ReplaceZone(std::shared_ptr<DeliveryZone> zone);
        [[nodiscard]] double BaseDeliveryCost() const;
        [[nodiscard]] virtual int GetPriorityLevel() const
        {
            return 0;
        }

    private:
        static constexpr auto DEFAULT_ADDRESS = "Не указан";
        static constexpr auto DEFAULT_RECIPIENT = "Получатель не указан";

        inline static IdType s_lastOrderId{ 1000 };
        inline static std::uint32_t s_createdCount{ 0 };

        IdType m_orderId{ 0 };
        std::string m_deliveryAddress{ DEFAULT_ADDRESS };
        std::string m_recipientName{ DEFAULT_RECIPIENT };
        Status m_status{ Status::eAccepted };
        Cargo m_cargo{};
        std::shared_ptr<DeliveryZone> m_zone{};
        std::weak_ptr<Courier> m_courier{};
        std::unique_ptr<ICostPolicy> m_costPolicy{};

        static IdType NextOrderId()
        {
            return ++s_lastOrderId;
        }
    };

    std::ostream& operator<<(std::ostream& out, const BaseOrder& order);

} // namespace courier
