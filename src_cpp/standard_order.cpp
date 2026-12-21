#include "standard_order.hpp"

#include <iostream>

namespace courier
{

    StandardOrder::StandardOrder()
        : BaseOrder()
        , m_isContactless{ false }
    {
        std::cout << "[Конструктор StandardOrder] Создан стандартный заказ №" << GetOrderId()
            << " (конструктор по умолчанию)\n";
    }

    StandardOrder::StandardOrder(std::string_view deliveryAddress,
        std::string_view recipientName,
        std::string_view cargoDesc,
        double weight,
        double declaredValue,
        bool fragile,
        std::shared_ptr<DeliveryZone> zone,
        bool isContactless,
        std::unique_ptr<ICostPolicy> costPolicy)
        : BaseOrder(deliveryAddress,
            recipientName,
            cargoDesc,
            weight,
            declaredValue,
            fragile,
            std::move(zone),
            std::move(costPolicy))
        , m_isContactless{ isContactless }
    {
        std::cout << "[Конструктор StandardOrder] Создан стандартный заказ №" << GetOrderId()
            << " (конструктор с параметрами)\n";
    }

    StandardOrder::StandardOrder(const StandardOrder& other)
        : BaseOrder(other)
        , m_isContactless{ other.m_isContactless }
    {
        std::cout << "[Конструктор копирования StandardOrder] Скопирован стандартный заказ №" << GetOrderId()
            << " (поверхностная копия: зона общая с оригиналом)\n";
    }

    StandardOrder::StandardOrder(StandardOrder&& other) noexcept
        : BaseOrder(std::move(other))
        , m_isContactless{ other.m_isContactless }
    {
        other.m_isContactless = false;
        std::cout << "[Конструктор перемещения StandardOrder] Перемещён стандартный заказ №" << GetOrderId() << "\n";
    }

    StandardOrder& StandardOrder::operator=(const StandardOrder& other)
    {
        if (this == &other)
        {
            std::cout << "[StandardOrder] Самоприсваивание проигнорировано (this == &other).\n";
            return *this;
        }

        BaseOrder::operator=(other);
        m_isContactless = other.m_isContactless;
        std::cout << "[StandardOrder] Присваивание копированием заказа №" << GetOrderId()
            << " (поверхностная копия)\n";
        return *this;
    }

    StandardOrder& StandardOrder::operator=(StandardOrder&& other) noexcept
    {
        if (this == &other)
        {
            return *this;
        }

        BaseOrder::operator=(std::move(other));
        m_isContactless = other.m_isContactless;
        other.m_isContactless = false;
        return *this;
    }

    StandardOrder::~StandardOrder() noexcept
    {
        if (GetOrderId() == 0)
        {
            std::cout << "[Деструктор StandardOrder] Удалён перемещённый стандартный заказ.\n";
        }
        else
        {
            std::cout << "[Деструктор StandardOrder] Удалён стандартный заказ №" << GetOrderId() << "\n";
        }
    }

    int StandardOrder::GetDeliveryDays() const
    {
        return 3;
    }

    std::string StandardOrder::GetOrderType() const
    {
        return "Стандартный";
    }

    std::string StandardOrder::Describe() const
    {
        return BaseOrder::Describe() + ", бесконтактная доставка: " + (m_isContactless ? "да" : "нет");
    }

    std::string StandardOrder::GetBindingInfo() const
    {
        return "StandardOrder::GetBindingInfo() — метод наследника (скрывает невиртуальный метод базы)";
    }

    std::string StandardOrder::GetTrackingCode() const
    {
        return "STD-" + std::to_string(GetOrderId());
    }

    std::string StandardOrder::GetTrackingStatus() const
    {
        return "Стандартный заказ №" + std::to_string(GetOrderId()) + ", статус: "
            + std::string(GetStatusStr()) + ", зона: " + std::string(GetZoneName());
    }

    bool StandardOrder::IsTrackable() const
    {
        return true;
    }

    std::unique_ptr<BaseOrder> StandardOrder::Clone() const
    {
        auto copy = std::make_unique<StandardOrder>(*this);
        copy->ReplaceZone(CloneZone());
        std::cout << "[StandardOrder] Clone(): создана глубокая копия заказа №"
            << copy->GetOrderId() << " (собственная зона: " << copy->GetZoneName() << ")\n";
        return copy;
    }

} // namespace courier
