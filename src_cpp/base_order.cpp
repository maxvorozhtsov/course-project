#include "base_order.hpp"

#include "exceptions.hpp"
#include "order_tracker.hpp"
#include "standard_cost_policy.hpp"

#include <iostream>
#include <ostream>
#include <sstream>

namespace courier
{

    BaseOrder::BaseOrder(std::unique_ptr<ICostPolicy> costPolicy)
        : m_orderId{ NextOrderId() }
        , m_zone{ std::make_shared<DeliveryZone>() }
        , m_costPolicy{ costPolicy ? std::move(costPolicy) : std::make_unique<StandardCostPolicy>() }
    {
        ++s_createdCount;
        std::cout << "[Конструктор BaseOrder] Создана базовая часть заказа №" << m_orderId
            << " (по умолчанию, зона: " << m_zone->GetName()
            << ", тариф: " << m_costPolicy->GetName() << ")\n";
    }

    BaseOrder::BaseOrder(std::string_view deliveryAddress,
        std::string_view recipientName,
        std::string_view cargoDesc,
        double weight,
        double declaredValue,
        bool fragile,
        std::shared_ptr<DeliveryZone> zone,
        std::unique_ptr<ICostPolicy> costPolicy)
        : m_orderId{ NextOrderId() }
        , m_deliveryAddress{ deliveryAddress }
        , m_recipientName{ recipientName }
        , m_cargo{ cargoDesc, weight, declaredValue, fragile }
        , m_zone{ zone ? std::move(zone) : std::make_shared<DeliveryZone>() }
        , m_costPolicy{ costPolicy ? std::move(costPolicy) : std::make_unique<StandardCostPolicy>() }
    {
        ++s_createdCount;
        std::cout << "[Конструктор BaseOrder] Создана базовая часть заказа №" << m_orderId
            << " (получатель: " << m_recipientName << ", зона: " << m_zone->GetName()
            << ", тариф: " << m_costPolicy->GetName() << ")\n";
    }

    BaseOrder::BaseOrder(const BaseOrder& other)
        : m_orderId{ other.m_orderId }
        , m_deliveryAddress{ other.m_deliveryAddress }
        , m_recipientName{ other.m_recipientName }
        , m_status{ other.m_status }
        , m_cargo{ other.m_cargo }
        , m_zone{ other.m_zone }
        , m_courier{ other.m_courier }
        , m_costPolicy{ other.m_costPolicy ? other.m_costPolicy->Clone() : std::make_unique<StandardCostPolicy>() }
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
        , m_costPolicy{ std::move(other.m_costPolicy) }
    {
        other.m_orderId = 0;
        std::cout << "[Конструктор перемещения BaseOrder] Перемещена базовая часть заказа №" << m_orderId << "\n";
    }

    BaseOrder& BaseOrder::operator=(const BaseOrder& other)
    {
        if (this != &other)
        {
            m_orderId = other.m_orderId;
            m_deliveryAddress = other.m_deliveryAddress;
            m_recipientName = other.m_recipientName;
            m_status = other.m_status;
            m_cargo = other.m_cargo;
            m_zone = other.m_zone;
            m_courier = other.m_courier;
            m_costPolicy = other.m_costPolicy ? other.m_costPolicy->Clone() : std::make_unique<StandardCostPolicy>();
        }
        return *this;
    }

    BaseOrder& BaseOrder::operator=(BaseOrder&& other) noexcept
    {
        if (this != &other)
        {
            m_orderId = other.m_orderId;
            m_deliveryAddress = std::move(other.m_deliveryAddress);
            m_recipientName = std::move(other.m_recipientName);
            m_status = other.m_status;
            m_cargo = std::move(other.m_cargo);
            m_zone = std::move(other.m_zone);
            m_courier = std::move(other.m_courier);
            m_costPolicy = std::move(other.m_costPolicy);
            other.m_orderId = 0;
        }
        return *this;
    }

    BaseOrder::~BaseOrder() noexcept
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

    std::string BaseOrder::GetBindingInfo() const
    {
        return "BaseOrder::GetBindingInfo() — невиртуальный метод базового класса (раннее связывание)";
    }

    std::string BaseOrder::GetCostPolicyName() const
    {
        if (!m_costPolicy)
        {
            return "нет";
        }
        return std::string{ m_costPolicy->GetName() };
    }

    void BaseOrder::SetCostPolicy(std::unique_ptr<ICostPolicy> policy)
    {
        if (!policy)
        {
            throw OrderRuleException{ "Нельзя установить пустую политику стоимости." };
        }
        m_costPolicy = std::move(policy);
    }

    double BaseOrder::CalculateDeliveryCost() const
    {
        if (!m_costPolicy)
        {
            return 0.0;
        }
        return m_costPolicy->CalculateCost(BaseDeliveryCost(),
            m_cargo.GetWeight(),
            m_cargo.GetIsFragile(),
            GetPriorityLevel());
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
            << ", срок: " << GetDeliveryDays() << " дн., стоимость: " << CalculateDeliveryCost()
            << " руб., тариф: " << GetCostPolicyName();
        return out.str();
    }

    void BaseOrder::AssignCourier(const std::shared_ptr<Courier>& courier)
    {
        if (!courier)
        {
            throw OrderRuleException{ "Передан пустой указатель на курьера." };
        }

        if (m_status != Status::eAccepted)
        {
            throw OrderRuleException{ "Заказ №" + std::to_string(m_orderId)
                + " нельзя назначить, его текущий статус: " + std::string(GetStatusStr()) };
        }

        courier->AddLoad(m_cargo.GetWeight());
        m_courier = courier;
        m_status = Status::eAssigned;
        std::cout << "[Order] Заказ №" << m_orderId << " успешно назначен курьеру "
            << courier->GetName() << ".\n";
    }

    void BaseOrder::StartDelivery()
    {
        if (m_status != Status::eAssigned)
        {
            throw OrderRuleException{ "Нельзя начать доставку заказа №" + std::to_string(m_orderId)
                + ": не назначен курьер." };
        }

        const auto courier = m_courier.lock();
        if (!courier)
        {
            throw OrderRuleException{ "Нельзя начать доставку заказа №" + std::to_string(m_orderId)
                + ": курьер больше не существует." };
        }

        m_status = Status::eInTransit;
        m_cargo.MarkAsInTransit();
        std::cout << "[Order] Заказ №" << m_orderId << " передан курьеру и теперь В ПУТИ.\n";
    }

    void BaseOrder::CompleteDelivery(bool recipientConfirmed)
    {
        if (m_status != Status::eInTransit)
        {
            throw OrderRuleException{ "Нельзя завершить заказ №" + std::to_string(m_orderId)
                + ", так как он не в пути." };
        }

        if (!recipientConfirmed)
        {
            throw ConfirmationRequiredException{ "Нельзя закрыть заказ №" + std::to_string(m_orderId)
                + " без подтверждения получения от адресата!" };
        }

        const auto courier = m_courier.lock();
        if (!courier)
        {
            throw OrderRuleException{ "Курьер заказа №" + std::to_string(m_orderId) + " недоступен." };
        }

        courier->RemoveLoad(m_cargo.GetWeight());
        m_status = Status::eDelivered;
        std::cout << "[Order] Заказ №" << m_orderId << " успешно ДОСТАВЛЕН по адресу: "
            << m_deliveryAddress << "\n";
    }

    void BaseOrder::RaiseCargoValue(double newValue)
    {
        m_cargo.UpdateDeclaredValue(newValue);
    }

    void BaseOrder::RenameZone(std::string_view newName)
    {
        if (!m_zone || newName.empty())
        {
            throw OrderRuleException{ "Нельзя переименовать зону заказа №" + std::to_string(m_orderId)
                + ": пустое имя зоны." };
        }
        m_zone->Rename(newName);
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

    std::ostream& operator<<(std::ostream& out, const BaseOrder& order)
    {
        return out << order.Describe();
    }

} // namespace courier
