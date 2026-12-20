#include "pickup_order.hpp"

#include "exceptions.hpp"

#include <iostream>

namespace courier
{

    PickupOrder::PickupOrder()
        : BaseOrder()
        , m_pickupPoint{ DEFAULT_PICKUP_POINT }
    {
        std::cout << "[Конструктор PickupOrder] Создан заказ самовывоза №" << GetOrderId()
            << " (конструктор по умолчанию)\n";
    }

    PickupOrder::PickupOrder(std::string_view deliveryAddress,
        std::string_view recipientName,
        std::string_view cargoDesc,
        double weight,
        double declaredValue,
        bool fragile,
        std::shared_ptr<DeliveryZone> zone,
        std::string_view pickupPoint,
        std::unique_ptr<ICostPolicy> costPolicy)
        : BaseOrder(deliveryAddress,
            recipientName,
            cargoDesc,
            weight,
            declaredValue,
            fragile,
            std::move(zone),
            std::move(costPolicy))
        , m_pickupPoint{ pickupPoint.empty() ? std::string{ DEFAULT_PICKUP_POINT } : std::string{ pickupPoint } }
    {
        if (pickupPoint.empty())
        {
            throw OrderRuleException{ "Не указан пункт выдачи для заказа самовывоза." };
        }
        std::cout << "[Конструктор PickupOrder] Создан заказ самовывоза №" << GetOrderId()
            << " (пункт выдачи: " << m_pickupPoint << ")\n";
    }

    PickupOrder::PickupOrder(const PickupOrder& other)
        : BaseOrder(other)
        , m_pickupPoint{ other.m_pickupPoint }
    {
        std::cout << "[Конструктор копирования PickupOrder] Скопирован заказ самовывоза №" << GetOrderId() << "\n";
    }

    PickupOrder::PickupOrder(PickupOrder&& other) noexcept
        : BaseOrder(std::move(other))
        , m_pickupPoint{ std::move(other.m_pickupPoint) }
    {
        other.m_pickupPoint.clear();
        std::cout << "[Конструктор перемещения PickupOrder] Перемещён заказ самовывоза №" << GetOrderId() << "\n";
    }

    PickupOrder& PickupOrder::operator=(const PickupOrder& other)
    {
        if (this == &other)
        {
            std::cout << "[PickupOrder] Самоприсваивание проигнорировано (this == &other).\n";
            return *this;
        }

        BaseOrder::operator=(other);
        m_pickupPoint = other.m_pickupPoint;
        std::cout << "[PickupOrder] Присваивание копированием заказа №" << GetOrderId() << "\n";
        return *this;
    }

    PickupOrder& PickupOrder::operator=(PickupOrder&& other) noexcept
    {
        if (this == &other)
        {
            return *this;
        }

        BaseOrder::operator=(std::move(other));
        m_pickupPoint = std::move(other.m_pickupPoint);
        other.m_pickupPoint.clear();
        return *this;
    }

    PickupOrder::~PickupOrder() noexcept
    {
        if (GetOrderId() == 0)
        {
            std::cout << "[Деструктор PickupOrder] Удалён перемещённый заказ самовывоза.\n";
        }
        else
        {
            std::cout << "[Деструктор PickupOrder] Удалён заказ самовывоза №" << GetOrderId() << "\n";
        }
    }

    int PickupOrder::GetDeliveryDays() const
    {
        return 1;
    }

    std::string PickupOrder::GetOrderType() const
    {
        return "Самовывоз";
    }

    std::string PickupOrder::Describe() const
    {
        return BaseOrder::Describe() + ", пункт выдачи: " + m_pickupPoint + " (самовывоз)";
    }

    std::string PickupOrder::GetBindingInfo() const
    {
        return "PickupOrder::GetBindingInfo() — метод наследника (скрывает невиртуальный метод базы)";
    }

    std::unique_ptr<BaseOrder> PickupOrder::Clone() const
    {
        return std::make_unique<PickupOrder>(*this);
    }

} // namespace courier
