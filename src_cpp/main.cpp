#include "algorithms.hpp"
#include "delivery_zone.hpp"
#include "express_order.hpp"
#include "money.hpp"
#include "order_catalog.hpp"
#include "order_queries.hpp"
#include "pickup_order.hpp"
#include "standard_order.hpp"

#include <clocale>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>

namespace
{

    void PrintSectionTitle(const char* title)
    {
        std::cout << "\n=========================================================\n";
        std::cout << title << "\n";
        std::cout << "=========================================================\n";
    }

} // namespace

int main()
{
    std::setlocale(LC_ALL, "Russian");

    PrintSectionTitle("1. ПЕРЕГРУЗКА ФУНКЦИЙ: ПОИСК ЗАКАЗА ПО АДРЕСУ И ПО НОМЕРУ");
    {
        courier::OrderCatalog<courier::BaseOrder> catalog{ "Все заказы" };
        catalog.Add(std::make_unique<courier::StandardOrder>(
            "ул. Ленина, 45, кв. 12", "Иванов И.И.", "Холодильник малый", 28.0, 25000.0, true,
            std::make_shared<courier::DeliveryZone>("Зона A-1", 100.0), false));
        catalog.Add(std::make_unique<courier::ExpressOrder>(
            "пр. Мира, 10", "Петров П.П.", "Документы", 0.5, 500.0, false,
            std::make_shared<courier::DeliveryZone>("Зона B-7", 140.0), 2));
        catalog.Add(std::make_unique<courier::PickupOrder>(
            "ул. Мира, 3", "Орлов О.О.", "Книги", 3.0, 1500.0, false,
            std::make_shared<courier::DeliveryZone>("Зона P-1", 60.0), "Пункт выдачи №5"));

        const std::string_view address = catalog[0].GetDeliveryAddress();
        const courier::BaseOrder::IdType expressId = catalog[1].GetOrderId();

        std::cout << "Ищем по адресу \"" << address << "\" — перегрузка FindOrder(catalog, std::string_view):\n";
        if (const auto* found = courier::FindOrder(catalog, address))
        {
            std::cout << "  Найден заказ №" << found->GetOrderId() << " (" << found->GetOrderType() << "): "
                << *found << "\n";
        }

        std::cout << "Ищем по номеру " << expressId << " — перегрузка FindOrder(catalog, IdType):\n";
        if (const auto* found = courier::FindOrder(catalog, expressId))
        {
            std::cout << "  Найден заказ №" << found->GetOrderId() << " (" << found->GetOrderType() << "): "
                << *found << "\n";
        }

        std::cout << "\n--- Вывод через свободную функцию operator<<(ostream&, const BaseOrder&) ---\n";
        for (const auto& order : catalog.Items())
        {
            std::cout << *order << "\n";
        }
    }

    PrintSectionTitle("2. ПЕРЕГРУЗКА ОПЕРАТОРОВ: MONEY, DELIVERYZONE, СРАВНЕНИЯ");
    {
        const courier::Money dailyFine{ 10 };
        const courier::Money deposit{ 250, 50 };

        courier::Money total = dailyFine * 12 + deposit;
        std::cout << "dailyFine * 12 + deposit = " << total << "\n";

        total += courier::Money{ 0, 99 };
        std::cout << "total += Money{0, 99} = " << total << "\n";

        courier::Money scaled{ 5, 25 };
        scaled *= 3;
        std::cout << "Money{5, 25} *= 3 = " << scaled << "\n";
        std::cout << "total * 2 = " << (total * 2) << ", 2 * total = " << (2 * total) << "\n";

        std::cout << std::boolalpha;
        std::cout << "dailyFine == Money{10, 0}: " << (dailyFine == courier::Money{ 10, 0 }) << "\n";
        std::cout << "dailyFine != Money{10, 0}: " << (dailyFine != courier::Money{ 10, 0 }) << "\n";
        std::cout << "dailyFine < deposit: " << (dailyFine < deposit) << "\n";
        std::cout << "deposit > dailyFine: " << (deposit > dailyFine) << "\n";

        const courier::DeliveryZone zoneA{ "Зона A-1", 100.0 };
        const courier::DeliveryZone zoneACopy{ "Зона A-1", 100.0 };
        const courier::DeliveryZone zoneB{ "Зона B-7", 140.0 };
        std::cout << "DeliveryZone zoneA == zoneACopy: " << (zoneA == zoneACopy) << "\n";
        std::cout << "DeliveryZone zoneA < zoneB: " << (zoneA < zoneB) << "\n";
    }

    PrintSectionTitle("3. ШАБЛОННАЯ ФУНКЦИЯ Percent<T> С КОНЦЕПТОМ Numeric");
    {
        std::cout << "Percent(3, 12) [T = int] = " << courier::Percent(3, 12) << "\n";
        std::cout << "Percent(28.0, 100.0) [T = double] = " << courier::Percent(28.0, 100.0) << "\n";
        std::cout << "Percent(1500.0, 2000.0) [T = double] = " << courier::Percent(1500.0, 2000.0) << "\n";
        // courier::Percent(std::string{ "3" }, std::string{ "12" }); // ошибка компиляции: std::string не удовлетворяет concept Numeric
    }

    PrintSectionTitle("4. ШАБЛОННЫЙ КЛАСС OrderCatalog<T> С КОНЦЕПТОМ std::derived_from");
    {
        courier::OrderCatalog<courier::StandardOrder> standards{ "Стандартные заказы" };
        standards.Add(std::make_unique<courier::StandardOrder>(
            "ул. Ленина, 45, кв. 12", "Иванов И.И.", "Холодильник малый", 28.0, 25000.0, true,
            std::make_shared<courier::DeliveryZone>("Зона A-1", 100.0), false));
        standards.Add(std::make_unique<courier::StandardOrder>(
            "ул. Мира, 3", "Орлов О.О.", "Книги", 3.0, 1500.0, false,
            std::make_shared<courier::DeliveryZone>("Зона P-1", 60.0), true));

        courier::OrderCatalog<courier::ExpressOrder> expressOrders{ "Экспресс-заказы" };
        expressOrders.Add(std::make_unique<courier::ExpressOrder>(
            "пр. Мира, 10", "Петров П.П.", "Документы", 0.5, 500.0, false,
            std::make_shared<courier::DeliveryZone>("Зона B-7", 140.0), 2));

        std::cout << "Каталог StandardOrder: размер = " << standards.Size()
            << ", суммарная стоимость = " << standards.TotalCost() << " руб.\n";
        std::cout << "standards[0] как StandardOrder&: " << standards[0]
            << " | бесконтактная доставка: " << standards[0].GetIsContactless() << "\n";

        std::cout << "Каталог ExpressOrder: размер = " << expressOrders.Size()
            << ", суммарная стоимость = " << expressOrders.TotalCost() << " руб.\n";
        std::cout << "expressOrders[0] как ExpressOrder&: " << expressOrders[0]
            << " | приоритет: " << expressOrders[0].GetPriority() << "\n";

        courier::OrderCatalog<courier::BaseOrder> allOrders{ "Все заказы" };
        allOrders.Add(std::make_unique<courier::PickupOrder>(
            "ул. Мира, 3", "Орлов О.О.", "Книги", 3.0, 1500.0, false,
            std::make_shared<courier::DeliveryZone>("Зона P-1", 60.0), "Пункт выдачи №5"));

        allOrders.TakeAll(standards);
        allOrders.TakeAll(expressOrders);

        std::cout << "После TakeAll<U>: allOrders.Size() = " << allOrders.Size()
            << ", standards.Size() = " << standards.Size()
            << ", expressOrders.Size() = " << expressOrders.Size() << "\n";
        std::cout << "Суммарная стоимость allOrders = " << allOrders.TotalCost() << " руб.\n";
        for (const auto& order : allOrders.Items())
        {
            std::cout << "  " << *order << "\n";
        }
    }

    std::cout << "\n=========================================================\n";
    std::cout << "ГОТОВО: статический полиморфизм (перегрузка, friend, шаблоны, концепты)\n";
    std::cout << "=========================================================\n";
    return 0;
}
