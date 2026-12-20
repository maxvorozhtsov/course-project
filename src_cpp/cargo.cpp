#include "cargo.hpp"

#include "exceptions.hpp"

#include <iostream>

namespace courier
{

    Cargo::Cargo()
    {
        std::cout << "[Конструктор Cargo] Создан груз по умолчанию: " << m_description << "\n";
    }

    Cargo::Cargo(std::string_view description, double weight, double declaredValue, bool isFragile)
        : m_description{ description }
        , m_isFragile{ isFragile }
    {
        if (weight <= 0.0)
        {
            throw InvalidCargoException{ "Вес груза должен быть больше 0 кг." };
        }

        if (declaredValue < 0.0)
        {
            throw InvalidCargoException{ "Объявленная ценность не может быть отрицательной." };
        }

        m_weight = weight;
        m_declaredValue = declaredValue;

        std::cout << "[Конструктор Cargo] Создан груз: \"" << m_description << "\" (" << m_weight << " кг)\n";
    }

    Cargo::~Cargo() noexcept
    {
        std::cout << "[Деструктор Cargo] Уничтожен груз: \"" << m_description << "\"\n";
    }

    void Cargo::UpdateDeclaredValue(double newValue)
    {
        if (m_isInTransit && newValue > m_declaredValue)
        {
            throw CargoRuleException{ "Нельзя повысить объявленную ценность груза \"" + m_description
                + "\", так как он уже в пути!" };
        }

        if (newValue < 0.0)
        {
            throw CargoRuleException{ "Ценность не может быть отрицательной." };
        }

        m_declaredValue = newValue;
        std::cout << "[Cargo] Новая объявленная ценность груза \"" << m_description << "\": "
            << m_declaredValue << " руб.\n";
    }

    void Cargo::MarkAsInTransit() noexcept
    {
        m_isInTransit = true;
    }

    void Cargo::PrintInfo() const
    {
        std::cout << "  Груз: " << m_description
            << " | Вес: " << m_weight << " кг"
            << " | Ценность: " << m_declaredValue << " руб."
            << " | Хрупкий: " << (m_isFragile ? "Да" : "Нет") << "\n";
    }

} // namespace courier
