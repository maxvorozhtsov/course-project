#include "base_order.hpp"

#include "order_tracker.hpp"

#include <iostream>
#include <sstream>

namespace courier
{

    BaseOrder::BaseOrder()
        : m_orderId{ NextOrderId() }
        , m_zone{ std::make_shared<DeliveryZone>() }
    {
        ++s_createdCount;
        std::cout << "[Конструктор BaseOrder] Создана базовая часть заказа №" << m_orderId
            << " (по умолчанию, зона: " << m_zone->GetName() << ")\n";
    }

    BaseOrder::BaseOrder(std::string_view deliveryAddress,
        std::string_view recipientName,
        std::string_view cargoDesc,
        double weight,
        double declaredValue,
        bool fragile,
        std::shared_ptr<DeliveryZone> zone)
        : m_orderId{ NextOrderId() }
        , m_deliveryAddress{ deliveryAddress }
        , m_recipientName{ recipientName }
        , m_cargo{ cargoDesc, weight, declaredValue, fragile }
        , m_zone{ zone ? std::move(zone) : std::make_shared<DeliveryZone>() }
    {
        ++s_createdCount;
        std::cout << "[Конструктор BaseOrder] Создана базовая часть заказа №" << m_orderId
            << " (получатель: " << m_recipientName << ", зона: " << m_zone->GetName() << ")\n";
    }

    BaseOrder::BaseOrder(const BaseOrder& other)
        : m_orderId{ other.m_orderId }
        , m_deliveryAddress{ other.m_deliveryAddress }
        , m_recipientName{ other.m_recipientName }
        , m_status{ other.m_status }
        , m_cargo{ other.m_cargo }
        , m_zone{ other.m_zone }
        , m_courier{ other.m_courier }
    {
        std::cout << "[Конструктор копирования BaseOrder] Скопирована базовая часть заказа №" << m_orderId << "\n";
    }

    BaseOrder::BaseOrder(BaseOrder&& other) noexcept
        : m_orderId{ other.m_orderId }
        , m_deliveryAddress{ std::move(other.m_deliveryAddress) }
        , m_recipientName{ std::move(other.m_recipientName) }
        , m_status{ other.m_status }
        , m_cargo{ std::move(other.m_cargo) }
        , m_zone{ std::move(other.m_zone) }
        , m_courier{ std::move(other.m_courier) }
    {
        other.m_orderId = 0;
        std::cout << "[Конструктор перемещения BaseOrder] Перемещена базовая часть заказа №" << m_orderId << "\n";
    }

    BaseOrder::~BaseOrder()
    {
        if (m_orderId == 0)
        {
            std::cout << "[Деструктор BaseOrder] Уничтожена базовая часть перемещённого заказа.\n";
        }
        else
        {
            std::cout << "[Деструктор BaseOrder] Уничтожена базовая часть заказа №" << m_orderId << "\n";
        }
    }

    std::string BaseOrder::Header() const
    {
        std::ostringstream out;
        out << "Заказ №" << m_orderId << " (" << GetOrderType() << ") для " << m_recipientName
            << ", адрес: " << m_deliveryAddress;
        if (m_zone)
        {
            out << ", зона: " << m_zone->GetName();
        }
        return out.str();
    }

    std::string BaseOrder::CargoSummary() const
    {
        std::ostringstream out;
        out << "груз: \"" << m_cargo.GetDescription() << "\", вес: " << m_cargo.GetWeight()
            << " кг, ценность: " << m_cargo.GetDeclaredValue() << " руб., хрупкий: "
            << (m_cargo.GetIsFragile() ? "да" : "нет");
        return out.str();
    }

    std::shared_ptr<DeliveryZone> BaseOrder::CloneZone() const
    {
        if (!m_zone)
        {
            return std::make_shared<DeliveryZone>();
        }
        return std::make_shared<DeliveryZone>(*m_zone);
    }

    void BaseOrder::ReplaceZone(std::shared_ptr<DeliveryZone> zone)
    {
        m_zone = zone ? std::move(zone) : std::make_shared<DeliveryZone>();
    }

    double BaseOrder::BaseDeliveryCost() const
    {
        if (!m_zone)
        {
            return 0.0;
        }
        return m_zone->CalculateBaseCost(m_cargo.GetWeight());
    }

    std::string BaseOrder::Describe() const
    {
        std::ostringstream out;
        out << Header() << ", " << CargoSummary()
            << ", срок: " << GetDeliveryDays() << " дн., стоимость: " << CalculateDeliveryCost() << " руб.";
        return out.str();
    }

    bool BaseOrder::AssignCourier(const std::shared_ptr<Courier>& courier)
    {
        if (!courier)
        {
            std::cout << "[Отказ Order] Передан пустой указатель на курьера.\n";
            return false;
        }

        if (m_status != Status::eAccepted)
        {
            std::cout << "[Отказ Order] Заказ №" << m_orderId << " нельзя назначить, его текущий статус: "
                << GetStatusStr() << "\n";
            return false;
        }

        if (!courier->TryAddLoad(m_cargo.GetWeight()))
        {
            std::cout << "[Order] Назначение заказа №" << m_orderId << " курьеру " << courier->GetName()
                << " отклонено.\n";
            return false;
        }

        m_courier = courier;
        m_status = Status::eAssigned;
        std::cout << "[Order] Заказ №" << m_orderId << " успешно назначен курьеру " << courier->GetName() << ".\n";
        return true;
    }

    bool BaseOrder::StartDelivery()
    {
        if (m_status != Status::eAssigned)
        {
            std::cout << "[Отказ Order] Нельзя начать доставку заказа №" << m_orderId << ": не назначен курьер.\n";
            return false;
        }

        const auto courier = m_courier.lock();
        if (!courier)
        {
            std::cout << "[Отказ Order] Нельзя начать доставку заказа №" << m_orderId
                << ": курьер больше не существует.\n";
            return false;
        }

        m_status = Status::eInTransit;
        m_cargo.MarkAsInTransit();
        std::cout << "[Order] Заказ №" << m_orderId << " передан курьеру и теперь В ПУТИ.\n";
        return true;
    }

    bool BaseOrder::CompleteDelivery(bool recipientConfirmed)
    {
        if (m_status != Status::eInTransit)
        {
            std::cout << "[Отказ Order] Нельзя завершить заказ №" << m_orderId << ", так как он не в пути.\n";
            return false;
        }

        if (!recipientConfirmed)
        {
            std::cout << "[Отказ Order] Нельзя закрыть заказ №" << m_orderId
                << " без подтверждения получения от адресата!\n";
            return false;
        }

        m_status = Status::eDelivered;
        if (const auto courier = m_courier.lock())
        {
            courier->RemoveLoad(m_cargo.GetWeight());
        }
        else
        {
            std::cout << "[Order] Курьер уже уничтожен: загрузка не снята.\n";
        }

        std::cout << "[Order] Заказ №" << m_orderId << " успешно ДОСТАВЛЕН по адресу: " << m_deliveryAddress << "\n";
        return true;
    }

    bool BaseOrder::TryRaiseCargoValue(double newValue)
    {
        return m_cargo.UpdateDeclaredValue(newValue);
    }

    bool BaseOrder::RenameZone(std::string_view newName)
    {
        if (!m_zone || newName.empty())
        {
            return false;
        }
        m_zone->Rename(newName);
        return true;
    }

    void BaseOrder::RegisterWith(OrderTracker& tracker) const
    {
        tracker.Accept(*this);
    }

    void BaseOrder::PrintOrderDetails() const
    {
        std::string courierName{ "Не назначен" };
        if (const auto courier = m_courier.lock())
        {
            courierName = courier->GetName();
        }
        else if (m_status != Status::eAccepted)
        {
            courierName = "Недоступен (объект уничтожен)";
        }

        std::cout << "=== Заказ №" << m_orderId << " [" << GetStatusStr() << "] ===\n"
            << "  " << Describe() << "\n"
            << "  Курьер: " << courierName << "\n";
    }

    std::string_view BaseOrder::GetStatusStr() const
    {
        switch (m_status)
        {
        case Status::eAccepted:
            return "Принят";
        case Status::eAssigned:
            return "Назначен";
        case Status::eInTransit:
            return "В пути";
        case Status::eDelivered:
            return "Доставлен";
        default:
            return "Неизвестно";
        }
    }

} // namespace courier
