#include "courier.hpp"

#include "exceptions.hpp"

#include <iostream>
#include <sstream>

namespace courier
{

    namespace
    {

        std::string FormatNumber(double value)
        {
            std::ostringstream out;
            out << value;
            return out.str();
        }

    } // namespace

    Courier::Courier()
    {
        std::cout << "[Конструктор Courier] Создан курьер по умолчанию: " << m_name << "\n";
    }

    Courier::Courier(std::string_view name, VehicleType vehicleType, double maxCapacity)
        : m_name{ name }
        , m_vehicleType{ vehicleType }
        , m_maxCapacity{ maxCapacity }
    {
        if (maxCapacity <= 0.0)
        {
            throw InvalidCourierException{ "Грузоподъёмность курьера должна быть больше 0 кг." };
        }

        std::cout << "[Конструктор Courier] Нанят курьер: " << m_name << " (" << GetVehicleTypeStr()
            << ", макс. " << m_maxCapacity << " кг)\n";
    }

    Courier::~Courier() noexcept
    {
        std::cout << "[Деструктор Courier] Удалён объект курьера: " << m_name << "\n";
    }

    void Courier::OpenShift()
    {
        if (m_isShiftOpen)
        {
            throw OrderRuleException{ "У курьера " + m_name + " уже открыта активная смена!" };
        }

        m_isShiftOpen = true;
        std::cout << "[Courier] Курьер " << m_name << " открыл рабочую смену.\n";
    }

    void Courier::CloseShift()
    {
        if (m_currentLoad > 0.0)
        {
            throw OrderRuleException{ "Нельзя закрыть смену: у курьера " + m_name
                + " ещё есть груз на руках (" + FormatNumber(m_currentLoad) + " кг)!" };
        }

        m_isShiftOpen = false;
        std::cout << "[Courier] Курьер " << m_name << " закрыл рабочую смену.\n";
    }

    void Courier::AddLoad(double weight)
    {
        if (!m_isShiftOpen)
        {
            throw OrderRuleException{ "Курьер " + m_name + " не на смене!" };
        }

        if (m_currentLoad + weight > m_maxCapacity)
        {
            std::ostringstream message;
            message << "Перегруз! Курьер " << m_name << " (" << GetVehicleTypeStr()
                << ") может взять ещё только " << GetAvailableCapacity() << " кг, а груз весит "
                << weight << " кг.";
            throw CourierOverloadException{ message.str() };
        }

        m_currentLoad += weight;
        std::cout << "[Courier] Курьер " << m_name << " принял груз (" << weight
            << " кг). Текущая загрузка: " << m_currentLoad << "/" << m_maxCapacity << " кг.\n";
    }

    void Courier::RemoveLoad(double weight) noexcept
    {
        m_currentLoad -= weight;
        if (m_currentLoad < 0.0)
        {
            m_currentLoad = 0.0;
        }
    }

    void Courier::PrintStatus() const
    {
        std::cout << "Курьер: " << m_name << " | Транспорт: " << GetVehicleTypeStr()
            << " | Смена: " << (m_isShiftOpen ? "Открыта" : "Закрыта")
            << " | Загрузка: " << m_currentLoad << "/" << m_maxCapacity << " кг\n";
    }

    std::string_view Courier::GetVehicleTypeStr() const
    {
        switch (m_vehicleType)
        {
        case VehicleType::eFoot:
            return "Пеший";
        case VehicleType::eBicycle:
            return "Велосипед";
        case VehicleType::eMotorcycle:
            return "Мотоцикл";
        case VehicleType::eCar:
            return "Автомобиль";
        default:
            return "Неизвестно";
        }
    }

} // namespace courier
