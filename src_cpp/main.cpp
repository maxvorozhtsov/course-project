#include "algorithms.hpp"
#include "delivery_zone.hpp"
#include "dispatch.hpp"
#include "express_order.hpp"
#include "money.hpp"
#include "order_catalog.hpp"
#include "order_queries.hpp"
#include "pickup_order.hpp"
#include "standard_order.hpp"

#include <algorithm>
#include <clocale>
#include <iostream>
#include <memory>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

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

    // ЛР6: вызов с недопустимым типом не компилируется (std::string не удовлетворяет concept Numeric):
    // courier::Percent(std::string{ "3" }, std::string{ "12" });

    const auto printAll = [](std::string_view title, const auto& container) {
        std::cout << title << ": ";
        std::ranges::for_each(container, [](const auto& element) {
            std::cout << element << "; ";
        });
        std::cout << "\n";
    };

    courier::DispatchService service;
    service.AddOrder(std::make_unique<courier::StandardOrder>(
        "ул. Ленина, 45, кв. 12", "Иванов И.И.", "Холодильник малый", 28.0, 25000.0, true,
        std::make_shared<courier::DeliveryZone>("Зона A-1", 100.0), false));
    service.AddOrder(std::make_unique<courier::ExpressOrder>(
        "пр. Мира, 10", "Петров П.П.", "Документы", 0.5, 500.0, false,
        std::make_shared<courier::DeliveryZone>("Зона B-7", 140.0), 2));
    service.AddOrder(std::make_unique<courier::PickupOrder>(
        "ул. Мира, 3", "Орлов О.О.", "Книги", 3.0, 1500.0, false,
        std::make_shared<courier::DeliveryZone>("Зона P-1", 60.0), "Пункт выдачи №5"));
    service.AddOrder(std::make_unique<courier::ExpressOrder>(
        "ул. Строителей, 7", "Сидорова А.А.", "Стекло", 2.0, 3000.0, true,
        std::make_shared<courier::DeliveryZone>("Зона B-7", 140.0), 3));

    PrintSectionTitle("1. КОНТЕЙНЕРЫ: VECTOR, ARRAY, LIST, MAP, SPAN");
    std::cout << "std::vector<std::unique_ptr<BaseOrder>> — заказы базового и производных классов: "
        << service.OrderCount() << "\n";
    std::ranges::for_each(service.Orders(), [](const auto& order) {
        std::cout << "  " << *order << "\n";
    });

    printAll("std::array<Money, 3> — тарифы хранения", service.StorageRates());

    service.EnqueuePickup("Иванов");
    service.EnqueuePickup("Петров");
    service.EnqueuePickup("Сидорова");
    printAll("std::list<std::string> — очередь на выдачу", service.PickupQueue());
    const bool removedFromQueue = service.RemoveFromQueue("Петров");
    std::cout << "find + erase из std::list: \"Петров\" удалён = " << std::boolalpha << removedFromQueue << "\n";
    printAll("std::list<std::string> после удаления", service.PickupQueue());

    service.AddDebt("Петров", courier::Money{ 120 });
    service.AddDebt("Иванов", courier::Money{ 30 });
    service.AddDebt("Сидорова", courier::Money{ 15 });
    service.AddDebt("Иванов", courier::Money{ 20 });
    std::cout << "std::map<std::string, Money> — долги получателей (по алфавиту):\n";
    std::ranges::for_each(service.Debts(), [](const auto& entry) {
        std::cout << "  " << entry.first << ": " << entry.second << "\n";
    });
    std::cout << "  Итого долгов: " << service.TotalDebt() << "\n";

    const std::vector<courier::Money> fees{ courier::Money{ 120 }, courier::Money{ 250, 50 }, courier::Money{ 99, 99 } };
    std::cout << "std::span<const Money> TotalFees: весь вектор = " << courier::TotalFees(fees)
        << ", первые два = " << courier::TotalFees(std::span{ fees }.first(2))
        << ", std::array = " << courier::TotalFees(std::span<const courier::Money>{ service.StorageRates() }) << "\n";

    PrintSectionTitle("2. АЛГОРИТМЫ И ЛЯМБДЫ");
    const auto* foundByAddress = service.FindByAddress("ул. Ленина, 45, кв. 12");
    if (foundByAddress)
    {
        std::cout << "find_if по адресу: №" << foundByAddress->GetOrderId() << " (" << foundByAddress->GetOrderType() << ")\n";
        const auto* foundById = service.FindById(foundByAddress->GetOrderId());
        std::cout << "find_if по номеру " << foundByAddress->GetOrderId() << ": "
            << (foundById ? foundById->GetOrderType() : "не найден") << "\n";
    }

    const auto* cheapest = service.CheapestOrder();
    const auto* mostExpensive = service.MostExpensiveOrder();
    if (cheapest && mostExpensive)
    {
        std::cout << "min_element: дешёвый заказ №" << cheapest->GetOrderId() << " = " << cheapest->CalculateDeliveryCost()
            << " руб.; max_element: дорогой заказ №" << mostExpensive->GetOrderId() << " = "
            << mostExpensive->CalculateDeliveryCost() << " руб.\n";
    }

    service.SortByCostDescending();
    std::cout << "sort по стоимости (убывание): ";
    std::ranges::for_each(service.Orders(), [](const auto& order) {
        std::cout << "№" << order->GetOrderId() << "=" << order->CalculateDeliveryCost() << " руб.; ";
    });
    std::cout << "\n";

    const auto expressOrders = service.OrdersByType("Экспресс");
    std::cout << "copy_if (Экспресс): " << expressOrders.size() << " заказ(ов): ";
    std::ranges::for_each(expressOrders, [](const courier::BaseOrder* order) {
        std::cout << "№" << order->GetOrderId() << " ";
    });
    std::cout << "\n";

    const auto expressRecipients = service.ExpressRecipients();
    printAll("views::filter + views::transform (получатели экспресса)", expressRecipients);

    const auto costs = service.CalculateAllCosts();
    printAll("transform (стоимости заказов)", costs);
    std::cout << "any_of (есть хрупкий экспресс): " << service.HasFragileExpress() << std::noboolalpha << "\n";

    service.AddTask({ "Иванов", "Материалы", 0, true });
    service.AddTask({ "Петров", "Документы", 12, false });
    service.AddTask({ "Сидорова", "Оборудование", 40, false });
    service.AddTask({ "Козлов", "Книги", 2, false });
    const auto archive = service.ArchiveTasks();
    std::cout << "copy (архив задач): " << archive.size() << " записей\n";
    service.RemoveReturnedTasks();
    std::cout << "erase_if (удалены возвращённые задачи): осталось " << service.Tasks().size() << "\n";
    std::ranges::for_each(service.Tasks(), [](const courier::DeliveryTask& task) {
        std::cout << "  " << task.recipient << ": " << task.cargo << ", просрочка " << task.overdueDays << " дн.\n";
    });

    PrintSectionTitle("3. std::variant И std::visit");
    const std::vector<courier::Payment> payments{
        courier::Cash{ courier::Money{ 120 } },
        courier::Card{ courier::Money{ 400 }, "4421" },
        courier::Waiver{ "сотрудник" },
    };
    std::ranges::for_each(payments, [](const courier::Payment& payment) {
        std::cout << "  " << courier::DescribePayment(payment) << "\n";
    });
    courier::Money paid{};
    std::ranges::for_each(payments, [&paid](const courier::Payment& payment) {
        paid += courier::PaidAmount(payment);
    });
    std::cout << "  Оплачено наличными и картой (обобщённая лямбда в PaidAmount): " << paid << "\n";

    PrintSectionTitle("4. ЗАХВАТ ПЕРЕМЕННЫХ В ЛЯМБДАХ");
    int limit = 10;
    const auto byValue = [limit](const courier::DeliveryTask& task) {
        return task.overdueDays > limit;
    };
    const auto byReference = [&limit](const courier::DeliveryTask& task) {
        return task.overdueDays > limit;
    };
    std::cout << "при limit = " << limit
        << ": по значению = " << std::ranges::count_if(service.Tasks(), byValue)
        << ", по ссылке = " << std::ranges::count_if(service.Tasks(), byReference) << "\n";
    limit = 30;
    std::cout << "после limit = " << limit
        << ": по значению = " << std::ranges::count_if(service.Tasks(), byValue)
        << ", по ссылке = " << std::ranges::count_if(service.Tasks(), byReference) << "\n";

    service.SetOverdueLimit(5);
    std::cout << "захват [this]: задач с просрочкой > 5 дней = " << service.CountOverdueTasks() << "\n";
    service.SetOverdueLimit(20);
    std::cout << "захват [this]: задач с просрочкой > 20 дней = " << service.CountOverdueTasks() << "\n";

    PrintSectionTitle("5. std::function В ПОЛЕ: ЗАМЕНА ПОВЕДЕНИЯ");
    courier::LateFeeCalculator calculator{ [](int days) {
        return courier::Money{ 10 } * days;
    } };
    std::cout << "штраф 10 руб./день: 12 дней = " << calculator.FeeFor(12) << "\n";
    calculator.SetPolicy([](int days) {
        const courier::Money fine = courier::Money{ 5 } * days;
        return fine > courier::Money{ 100 } ? courier::Money{ 100 } : fine;
    });
    std::cout << "льготный (5 руб./день, не более 100): 12 дней = " << calculator.FeeFor(12)
        << ", 40 дней = " << calculator.FeeFor(40) << "\n";
    const auto lateFees = service.CalculateLateFees(calculator);
    printAll("transform: штрафы по просроченным задачам", lateFees);

    service.RemovePickupOrders();
    std::cout << "remove_if + erase (удалены заказы самовывоза): осталось " << service.OrderCount() << " заказов\n";

    PrintSectionTitle("6. ОБОБЩЁННАЯ ЛЯМБДА");
    printAll("std::array<Money, 3>", service.StorageRates());
    printAll("std::list<std::string>", service.PickupQueue());
    printAll("std::vector<Money>", lateFees);

    std::cout << "\n=========================================================\n";
    std::cout << "ГОТОВО: контейнеры, алгоритмы, views, variant, лямбды и std::function\n";
    std::cout << "=========================================================\n";
    return 0;
}
