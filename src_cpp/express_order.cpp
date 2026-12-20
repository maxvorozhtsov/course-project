#include "express_order.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>

namespace courier
{

    int ExpressOrder::NormalizePriority(int priority)
    {
        return std::clamp(priority, MIN_PRIORITY, MAX_PRIORITY);
    }

    ExpressOrder::ExpressOrder()
        : BaseOrder()
        , m_priority{ MIN_PRIORITY }
    {
        std::cout << "[Конструктор ExpressOrder] Создан экспресс-заказ №" << GetOrderId()
            << " (конструктор по умолчанию)\n";
    }

    ExpressOrder::ExpressOrder(std::string_view deliveryAddress,
        std::string_view recipientName,
        std::string_view cargoDesc,
        double weight,
        double declaredValue,
        bool fragile,
        std::shared_ptr<DeliveryZone> zone,
        int priority)
        : BaseOrder(deliveryAddress, recipientName, cargoDesc, weight, declaredValue, fragile, std::move(zone))
        , m_priority{ NormalizePriority(priority) }
    {
        std::cout << "[Конструктор ExpressOrder] Создан экспресс-заказ №" << GetOrderId()
            << " (конструктор с параметрами, приоритет " << m_priority << ")\n";
    }

    ExpressOrder::ExpressOrder(const ExpressOrder& other)
        : BaseOrder(other)
        , m_priority{ other.m_priority }
    {
        ReplaceZone(CloneZone());
        std::cout << "[Конструктор копирования ExpressOrder] Создана глубокая копия экспресс-заказа №"
            << GetOrderId() << " (собственная зона: " << GetZoneName() << ")\n";
    }

    ExpressOrder::ExpressOrder(ExpressOrder&& other) noexcept
        : BaseOrder(std::move(other))
        , m_priority{ other.m_priority }
    {
        other.m_priority = MIN_PRIORITY;
        std::cout << "[Конструктор перемещения ExpressOrder] Перемещён экспресс-заказ №" << GetOrderId() << "\n";
    }

    ExpressOrder& ExpressOrder::operator=(const ExpressOrder& other)
    {
        if (this == &other)
        {
            std::cout << "[ExpressOrder] Самоприсваивание проигнорировано (this == &other).\n";
            return *this;
        }

        BaseOrder::operator=(other);
        m_priority = other.m_priority;
        ReplaceZone(CloneZone());
        std::cout << "[ExpressOrder] Глубокое присваивание копированием заказа №" << GetOrderId() << "\n";
        return *this;
    }

    ExpressOrder& ExpressOrder::operator=(ExpressOrder&& other) noexcept
    {
        if (this == &other)
        {
            return *this;
        }

        BaseOrder::operator=(std::move(other));
        m_priority = other.m_priority;
        other.m_priority = MIN_PRIORITY;
        return *this;
    }

    ExpressOrder::~ExpressOrder()
    {
        if (GetOrderId() == 0)
        {
            std::cout << "[Деструктор ExpressOrder] Удалён перемещённый экспресс-заказ.\n";
        }
        else
        {
            std::cout << "[Деструктор ExpressOrder] Удалён экспресс-заказ №" << GetOrderId() << "\n";
        }
    }

    double ExpressOrder::CalculateDeliveryCost() const
    {
        return BaseDeliveryCost() * 1.5 + 500.0 * m_priority;
    }

    int ExpressOrder::GetDeliveryDays() const
    {
        return 1;
    }

    std::string ExpressOrder::GetOrderType() const
    {
        return "Экспресс";
    }

    std::string ExpressOrder::Describe() const
    {
        std::ostringstream out;
        out << Header() << ", " << CargoSummary()
            << ", приоритет: " << m_priority << ", срок: " << GetDeliveryDays()
            << " дн., стоимость: " << CalculateDeliveryCost() << " руб. (экспресс-тариф)";
        return out.str();
    }

    std::unique_ptr<BaseOrder> ExpressOrder::Clone() const
    {
        return std::make_unique<ExpressOrder>(*this);
    }

} // namespace courier
