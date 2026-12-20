#pragma once

#include "cargo.hpp"
#include "courier.hpp"
#include "delivery_zone.hpp"

#include <cstdint>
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

        virtual ~BaseOrder();

        bool AssignCourier(const std::shared_ptr<Courier>& courier);
        bool StartDelivery();
        bool CompleteDelivery(bool recipientConfirmed);
        bool TryRaiseCargoValue(double newValue);
        bool RenameZone(std::string_view newName);
        void RegisterWith(OrderTracker& tracker) const;
        void PrintOrderDetails() const;

        [[nodiscard]] virtual double CalculateDeliveryCost() const = 0;
        [[nodiscard]] virtual int GetDeliveryDays() const = 0;
        [[nodiscard]] virtual std::string GetOrderType() const = 0;
        [[nodiscard]] virtual std::string Describe() const;
        [[nodiscard]] virtual std::unique_ptr<BaseOrder> Clone() const = 0;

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
        BaseOrder();
        BaseOrder(std::string_view deliveryAddress,
            std::string_view recipientName,
            std::string_view cargoDesc,
            double weight,
            double declaredValue,
            bool fragile,
            std::shared_ptr<DeliveryZone> zone);
        BaseOrder(const BaseOrder& other);
        BaseOrder(BaseOrder&& other) noexcept;
        BaseOrder& operator=(const BaseOrder& other) = default;
        BaseOrder& operator=(BaseOrder&& other) noexcept = default;

        [[nodiscard]] std::string Header() const;
        [[nodiscard]] std::string CargoSummary() const;
        [[nodiscard]] std::shared_ptr<DeliveryZone> CloneZone() const;
        void ReplaceZone(std::shared_ptr<DeliveryZone> zone);
        [[nodiscard]] double BaseDeliveryCost() const;
        [[nodiscard]] const Cargo& GetCargoRef() const
        {
            return m_cargo;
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

        static IdType NextOrderId()
        {
            return ++s_lastOrderId;
        }
    };

} // namespace courier
