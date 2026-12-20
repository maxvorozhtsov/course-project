#include "express_order.hpp"
#include "order_tracker.hpp"
#include "standard_order.hpp"

#include <array>
#include <clocale>
#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

namespace
{

    void PrintSectionTitle(const char* title)
    {
        std::cout << "\n=========================================================\n";
        std::cout << title << "\n";
        std::cout << "=========================================================\n";
    }

    void DemonstrateStrings(const courier::BaseOrder& order)
    {
        const std::string address{ order.GetDeliveryAddress() };

        std::cout << "\n--- Обработка строк std::string ---\n";
        const std::string label = std::string(order.GetOrderType()) + " №"
            + std::to_string(order.GetOrderId()) + " — " + address;
        std::cout << "Конкатенация: " << label << "\n";

        const auto found = address.find("Ленина");
        std::cout << "Поиск find(\"Ленина\"): найдено = " << std::boolalpha
            << (found != std::string::npos) << ", позиция = "
            << (found == std::string::npos ? -1 : static_cast<int>(found)) << "\n";

        const std::string part = (found == std::string::npos)
            ? std::string{}
            : address.substr(found, 12);
        std::cout << "Подстрока substr(pos, 12): \"" << part << "\"\n";
        std::cout << "Сравнение адреса == \"ул. Ленина, 45, кв. 12\": "
            << (address == "ул. Ленина, 45, кв. 12") << "\n";
        std::cout << "Длина адреса в байтах (UTF-8): " << address.size() << "\n";
    }

} // namespace

int main()
{
    std::setlocale(LC_ALL, "Russian");

    PrintSectionTitle("1. АБСТРАКТНЫЙ КЛАСС, НАСЛЕДНИКИ, КОНСТРУКТОРЫ И СТАТИЧЕСКИЕ ЧЛЕНЫ");
    std::cout << "Статический счётчик до создания объектов: создано = "
        << courier::BaseOrder::GetCreatedCount()
        << ", последний номер = " << courier::BaseOrder::GetLastOrderId() << "\n";

    {
        std::cout << "\n--- Создание объектов разными конструкторами ---\n";
        courier::StandardOrder defaultOrder;

        const auto zoneA = std::make_shared<courier::DeliveryZone>("Зона A-1", 100.0);
        const auto zoneB = std::make_shared<courier::DeliveryZone>("Зона B-7", 140.0);

        courier::StandardOrder standard{
            "ул. Ленина, 45, кв. 12", "Иванов И.И.", "Холодильник малый", 28.0, 25000.0, true, zoneA, false
        };
        courier::ExpressOrder express{
            "пр. Мира, 10", "Петров П.П.", "Документы", 0.5, 500.0, false, zoneB, 2
        };

        std::cout << "\nСтатический счётчик после создания: создано = "
            << courier::BaseOrder::GetCreatedCount()
            << ", последний номер = " << courier::BaseOrder::GetLastOrderId() << "\n";

        std::cout << "\n--- Полиморфный вызов Describe(), CalculateDeliveryCost(), GetDeliveryDays() ---\n";
        const courier::BaseOrder* polymorphic[] = { &defaultOrder, &standard, &express };
        for (const courier::BaseOrder* order : polymorphic)
        {
            std::cout << order->Describe() << " | срок: " << order->GetDeliveryDays()
                << " дн. | стоимость: " << order->CalculateDeliveryCost() << " руб.\n";
        }

        std::cout << "\n--- Передача текущего объекта (*this) другому объекту ---\n";
        courier::OrderTracker tracker{ "Диспетчерская" };
        standard.RegisterWith(tracker);
        express.RegisterWith(tracker);

        DemonstrateStrings(standard);

        std::cout << "\n--- Конец блока: деструкторы вызываются в порядке, обратном созданию ---\n";
    }

    PrintSectionTitle("2. ВИРТУАЛЬНЫЙ ДЕСТРУКТОР: УНИЧТОЖЕНИЕ НАСЛЕДНИКА ЧЕРЕЗ unique_ptr<BaseOrder>");
    {
        std::unique_ptr<courier::BaseOrder> basePtr = std::make_unique<courier::ExpressOrder>(
            "ул. Гагарина, 12", "Кузнецов К.К.", "Ноутбук", 2.5, 80000.0, true,
            std::make_shared<courier::DeliveryZone>("Зона E-1", 150.0), 3);

        std::cout << "Тип объекта через базовый указатель: " << basePtr->GetOrderType() << "\n";
        basePtr->PrintOrderDetails();

        std::cout << "Вызываем basePtr.reset() — удаление наследника через указатель на базовый класс:\n";
        basePtr.reset();
    }

    PrintSectionTitle("3. МАССИВ unique_ptr<BaseOrder> С ОБЪЕКТАМИ РАЗНЫХ НАСЛЕДНИКОВ");
    {
        constexpr std::size_t ORDER_COUNT = 3;
        std::array<std::unique_ptr<courier::BaseOrder>, ORDER_COUNT> orders{};

        const auto zoneP1 = std::make_shared<courier::DeliveryZone>("Зона P-1", 90.0);
        const auto zoneP2 = std::make_shared<courier::DeliveryZone>("Зона P-2", 110.0);

        orders[0] = std::make_unique<courier::StandardOrder>(
            "ул. Строителей, 7", "Сидоров С.С.", "Телевизор", 10.0, 30000.0, true, zoneP1, true);
        orders[1] = std::make_unique<courier::ExpressOrder>(
            "пр. Ленина, 100", "Алексеева А.А.", "Паспорт", 0.1, 100.0, false, zoneP2, 1);
        orders[2] = std::make_unique<courier::StandardOrder>(
            "ул. Мира, 3", "Орлов О.О.", "Книги", 3.0, 1500.0, false, zoneP1, false);

        for (const auto& order : orders)
        {
            std::cout << "  [" << order->GetOrderId() << "] " << order->GetOrderType()
                << " | срок: " << order->GetDeliveryDays()
                << " дн. | стоимость: " << order->CalculateDeliveryCost() << " руб. | зона: "
                << order->GetZoneName() << "\n";
        }

        std::cout << "--- Конец блока: элементы массива уничтожаются в обратном порядке (2, 1, 0) ---\n";
    }

    PrintSectionTitle("4. ПОВЕРХНОСТНАЯ И ГЛУБОКАЯ КОПИЯ, ВИРТУАЛЬНОЕ КЛОНИРОВАНИЕ");
    {
        std::cout << "\n--- 4.1. Поверхностная копия StandardOrder (конструктор копирования по умолчанию) ---\n";
        const auto sharedZone = std::make_shared<courier::DeliveryZone>("Зона S-1", 120.0);
        courier::StandardOrder original{
            "ул. Строителей, 7", "Сидоров С.С.", "Телевизор", 10.0, 30000.0, true, sharedZone, false
        };
        courier::StandardOrder shallowCopy = original;

        std::cout << "До изменения: зона оригинала = " << original.GetZoneName()
            << ", зона копии = " << shallowCopy.GetZoneName() << "\n";
        shallowCopy.RenameZone("Зона S-2 (изменена через копию)");
        std::cout << "После RenameZone через shallowCopy:\n";
        std::cout << "  зона оригинала = " << original.GetZoneName() << "\n";
        std::cout << "  зона копии     = " << shallowCopy.GetZoneName() << "\n";
        std::cout << "  ID оригинала = " << original.GetOrderId()
            << ", ID копии = " << shallowCopy.GetOrderId() << " (копия сохраняет номер)\n";

        std::cout << "\n--- 4.2. Глубокая копия ExpressOrder (собственный конструктор копирования) ---\n";
        const auto deepZone = std::make_shared<courier::DeliveryZone>("Зона D-1", 130.0);
        courier::ExpressOrder expressOrigin{
            "ул. Гагарина, 12", "Кузнецов К.К.", "Ноутбук", 2.5, 80000.0, true, deepZone, 3
        };
        courier::ExpressOrder deepCopy = expressOrigin;

        std::cout << "До изменения: зона оригинала = " << expressOrigin.GetZoneName()
            << ", зона глубокой копии = " << deepCopy.GetZoneName() << "\n";
        deepCopy.RenameZone("Зона D-2 (изменена через глубокую копию)");
        std::cout << "После RenameZone через deepCopy:\n";
        std::cout << "  зона оригинала     = " << expressOrigin.GetZoneName() << "\n";
        std::cout << "  зона глубокой копии = " << deepCopy.GetZoneName() << "\n";

        std::cout << "\n--- 4.3. Виртуальный Clone() через указатель BaseOrder ---\n";
        std::unique_ptr<courier::BaseOrder> originalPtr = std::make_unique<courier::StandardOrder>(
            "ул. Мира, 3", "Орлов О.О.", "Книги", 3.0, 1500.0, false,
            std::make_shared<courier::DeliveryZone>("Зона C-1", 95.0), false);
        std::unique_ptr<courier::BaseOrder> clonedPtr = originalPtr->Clone();

        std::cout << "Оригинал: " << originalPtr->Describe() << "\n";
        std::cout << "Клон:     " << clonedPtr->Describe() << "\n";
        clonedPtr->RenameZone("Зона C-2 (изменена через клон)");
        std::cout << "После RenameZone через клон:\n";
        std::cout << "  зона оригинала = " << originalPtr->GetZoneName() << "\n";
        std::cout << "  зона клона     = " << clonedPtr->GetZoneName() << "\n";
        std::cout << "  тип клона сохранён: " << clonedPtr->GetOrderType() << "\n";

        std::cout << "\n--- Конец блока: уничтожение оригиналов и копий ---\n";
    }

    PrintSectionTitle("5. ПЕРЕМЕЩЕНИЕ, ПРИСВАИВАНИЕ И ПРОВЕРКА this");
    {
        std::cout << "\n--- 5.1. Конструктор перемещения StandardOrder ---\n";
        courier::StandardOrder movable{
            "ул. Мира, 1", "Орлов О.О.", "Книги", 3.0, 1500.0, false,
            std::make_shared<courier::DeliveryZone>("Зона M-1", 90.0), true
        };
        courier::StandardOrder moved = std::move(movable);
        std::cout << "Перемещённый заказ: " << moved.Describe() << "\n";

        std::cout << "\n--- 5.2. Присваивание ExpressOrder: проверка this и глубокая копия ---\n";
        courier::ExpressOrder target{
            "ул. Ленина, 1", "Цель", "Коробка", 1.0, 100.0, false,
            std::make_shared<courier::DeliveryZone>("Зона T-1", 80.0), 1
        };
        courier::ExpressOrder source{
            "ул. Ленина, 2", "Источник", "Плот", 2.0, 200.0, true,
            std::make_shared<courier::DeliveryZone>("Зона SR-1", 85.0), 2
        };

        courier::ExpressOrder& alias = source;
        source = alias;
        std::cout << "После самоприсваивания source = alias зона source = " << source.GetZoneName() << "\n";

        target = source;
        std::cout << "После target = source: зона target = " << target.GetZoneName()
            << ", зона source = " << source.GetZoneName() << "\n";
        target.RenameZone("Зона T-2 (изменена через target)");
        std::cout << "После RenameZone через target: зона target = " << target.GetZoneName()
            << ", зона source = " << source.GetZoneName() << " (глубокая копия)\n";

        std::cout << "\n--- Конец блока: деструкторы ---\n";
    }

    std::cout << "\n=========================================================\n";
    std::cout << "ИТОГО: создано заказов за программу = " << courier::BaseOrder::GetCreatedCount()
        << ", последний номер = " << courier::BaseOrder::GetLastOrderId() << "\n";
    std::cout << "=========================================================\n";
    return 0;
}
