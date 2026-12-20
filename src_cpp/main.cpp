#include "discount_cost_policy.hpp"
#include "exceptions.hpp"
#include "express_order.hpp"
#include "pickup_order.hpp"
#include "standard_cost_policy.hpp"
#include "standard_order.hpp"
#include "trackable.hpp"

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

    void PrintTrackingInfo(const courier::ITrackable& trackable)
    {
        if (!trackable.IsTrackable())
        {
            std::cout << "[ITrackable] Объект не поддерживает отслеживание.\n";
            return;
        }
        std::cout << "[ITrackable] Код: " << trackable.GetTrackingCode()
            << " | Статус: " << trackable.GetTrackingStatus() << "\n";
    }

    void TryTrack(courier::BaseOrder& order)
    {
        if (auto* trackable = dynamic_cast<courier::ITrackable*>(&order))
        {
            std::cout << "[dynamic_cast] Заказ №" << order.GetOrderId() << " ("
                << order.GetOrderType() << ") реализует ITrackable.\n";
            PrintTrackingInfo(*trackable);
        }
        else
        {
            std::cout << "[dynamic_cast] Заказ №" << order.GetOrderId() << " ("
                << order.GetOrderType() << ") НЕ реализует ITrackable: только самовывоз.\n";
        }
    }

} // namespace

int main()
{
    std::setlocale(LC_ALL, "Russian");

    PrintSectionTitle("1. ИНТЕРФЕЙС ITrackable, МНОЖЕСТВЕННОЕ НАСЛЕДОВАНИЕ И СВЯЗЫВАНИЕ");
    {
        const auto zoneA = std::make_shared<courier::DeliveryZone>("Зона A-1", 100.0);
        const auto zoneB = std::make_shared<courier::DeliveryZone>("Зона B-7", 140.0);
        const auto zoneC = std::make_shared<courier::DeliveryZone>("Зона P-1", 60.0);

        std::array<std::unique_ptr<courier::BaseOrder>, 3> orders{};
        orders[0] = std::make_unique<courier::StandardOrder>(
            "ул. Ленина, 45, кв. 12", "Иванов И.И.", "Холодильник малый", 28.0, 25000.0, true, zoneA, false);
        orders[1] = std::make_unique<courier::ExpressOrder>(
            "пр. Мира, 10", "Петров П.П.", "Документы", 0.5, 500.0, false, zoneB, 2);
        orders[2] = std::make_unique<courier::PickupOrder>(
            "ул. Мира, 3", "Орлов О.О.", "Книги", 3.0, 1500.0, false, zoneC, "Пункт выдачи №5");

        courier::BaseOrder& standardBase = *orders[0];
        const auto& standardDerived = static_cast<const courier::StandardOrder&>(*orders[0]);
        courier::BaseOrder& expressBase = *orders[1];
        const auto& expressDerived = static_cast<const courier::ExpressOrder&>(*orders[1]);
        courier::BaseOrder& pickupBase = *orders[2];

        std::cout << "\n--- Полиморфный массив unique_ptr<BaseOrder> ---\n";
        for (const auto& order : orders)
        {
            std::cout << "[" << order->GetOrderId() << "] " << order->GetOrderType()
                << " | дней: " << order->GetDeliveryDays()
                << " | стоимость: " << order->CalculateDeliveryCost()
                << " | тариф: " << order->GetCostPolicyName() << "\n";
        }

        std::cout << "\n--- Раннее и позднее связывание через BaseOrder& / BaseOrder* ---\n";
        std::cout << "standardBase.GetBindingInfo() [раннее, тип BaseOrder]: "
            << standardBase.GetBindingInfo() << "\n";
        std::cout << "standardBase.Describe()       [позднее, объект StandardOrder]: "
            << standardBase.Describe() << "\n";
        std::cout << "standardDerived.GetBindingInfo() [прямой вызов наследника]: "
            << standardDerived.GetBindingInfo() << "\n";
        std::cout << "expressBase.GetBindingInfo()  [раннее, тип BaseOrder]: "
            << expressBase.GetBindingInfo() << "\n";
        std::cout << "expressBase.Describe()        [позднее, объект ExpressOrder]: "
            << expressBase.Describe() << "\n";
        std::cout << "pickupBase.GetBindingInfo()   [раннее, тип BaseOrder]: "
            << pickupBase.GetBindingInfo() << "\n";
        std::cout << "pickupBase.Describe()         [позднее, объект PickupOrder]: "
            << pickupBase.Describe() << "\n";

        std::cout << "\n--- Работа через интерфейс ITrackable без знания конкретных классов ---\n";
        const courier::ITrackable& trackableStandard = standardDerived;
        const courier::ITrackable& trackableExpress = expressDerived;
        PrintTrackingInfo(trackableStandard);
        PrintTrackingInfo(trackableExpress);

        std::cout << "\n--- Проверка типа во время выполнения: dynamic_cast<ITrackable*> ---\n";
        for (auto& order : orders)
        {
            TryTrack(*order);
        }

        std::cout << "\n--- Конец блока 1: уничтожение заказов ---\n";
    }

    PrintSectionTitle("2. КОНФИГУРИРОВАНИЕ ПОВЕДЕНИЯ ОБЪЕКТОМ ICostPolicy");
    {
        const auto zone = std::make_shared<courier::DeliveryZone>("Зона C-1", 110.0);

        std::cout << "\n--- Статическое конфигурирование: политика передана в конструктор ---\n";
        courier::StandardOrder configured{
            "ул. Строителей, 7",
            "Сидоров С.С.",
            "Телевизор",
            10.0,
            30000.0,
            true,
            zone,
            false,
            std::make_unique<courier::DiscountCostPolicy>()
        };
        std::cout << "Заказ №" << configured.GetOrderId()
            << " | тариф: " << configured.GetCostPolicyName()
            << " | стоимость: " << configured.CalculateDeliveryCost() << " руб.\n";
        std::cout << configured.Describe() << "\n";

        std::cout << "\n--- Динамическое конфигурирование: SetCostPolicy меняет поведение ---\n";
        configured.SetCostPolicy(std::make_unique<courier::StandardCostPolicy>());
        std::cout << "После SetCostPolicy(StandardCostPolicy): тариф = " << configured.GetCostPolicyName()
            << " | стоимость = " << configured.CalculateDeliveryCost() << " руб.\n";

        configured.SetCostPolicy(std::make_unique<courier::ExpressCostPolicy>());
        std::cout << "После SetCostPolicy(ExpressCostPolicy): тариф = " << configured.GetCostPolicyName()
            << " | стоимость = " << configured.CalculateDeliveryCost() << " руб.\n";
        std::cout << configured.Describe() << "\n";

        std::cout << "\n--- Конец блока 2: уничтожение заказа ---\n";
    }

    PrintSectionTitle("3. ИСКЛЮЧЕНИЯ В ПРОВЕРКАХ ПРАВИЛ ПРЕДМЕТНОЙ ОБЛАСТИ");
    {
        const auto motoCourier = std::make_shared<courier::Courier>(
            "Алексей", courier::Courier::VehicleType::eMotorcycle, 15.0);
        const auto autoCourier = std::make_shared<courier::Courier>(
            "Дмитрий", courier::Courier::VehicleType::eCar, 100.0);
        motoCourier->OpenShift();
        autoCourier->OpenShift();

        courier::StandardOrder heavyOrder{
            "ул. Ленина, 45, кв. 12",
            "Иванов И.И.",
            "Холодильник малый",
            28.0,
            25000.0,
            true,
            std::make_shared<courier::DeliveryZone>("Зона A-1", 100.0),
            false
        };

        std::cout << "\n--- 3.1. Перегруз курьера: мотоциклист не берёт 28 кг ---\n";
        try
        {
            heavyOrder.AssignCourier(motoCourier);
            std::cout << "[успех] Заказ №" << heavyOrder.GetOrderId() << " назначен.\n";
        }
        catch (const courier::CourierOverloadException& error)
        {
            std::cout << "[catch CourierOverloadException const&] " << error.what() << "\n";
        }
        catch (const courier::DeliveryException& error)
        {
            std::cout << "[catch DeliveryException const&] " << error.what() << "\n";
        }
        catch (const std::exception& error)
        {
            std::cout << "[catch std::exception const&] " << error.what() << "\n";
        }

        std::cout << "\n--- 3.2. Корректное назначение подходящему курьеру (успешное действие) ---\n";
        try
        {
            heavyOrder.AssignCourier(autoCourier);
            std::cout << "[успех] Заказ №" << heavyOrder.GetOrderId()
                << " назначен курьеру " << autoCourier->GetName() << ".\n";
        }
        catch (const courier::DeliveryException& error)
        {
            std::cout << "[catch DeliveryException const&] " << error.what() << "\n";
        }
        catch (const std::exception& error)
        {
            std::cout << "[catch std::exception const&] " << error.what() << "\n";
        }

        std::cout << "\n--- 3.3. Правило №15: запрет повышать ценность груза в пути ---\n";
        try
        {
            heavyOrder.StartDelivery();
            heavyOrder.RaiseCargoValue(30000.0);
        }
        catch (const courier::CargoRuleException& error)
        {
            std::cout << "[catch CargoRuleException const&] " << error.what() << "\n";
        }
        catch (const courier::DeliveryException& error)
        {
            std::cout << "[catch DeliveryException const&] " << error.what() << "\n";
        }
        catch (const std::exception& error)
        {
            std::cout << "[catch std::exception const&] " << error.what() << "\n";
        }

        std::cout << "\n--- 3.4. Правило №6: запрет закрытия без подтверждения получателя ---\n";
        try
        {
            heavyOrder.CompleteDelivery(false);
        }
        catch (const courier::ConfirmationRequiredException& error)
        {
            std::cout << "[catch ConfirmationRequiredException const&] " << error.what() << "\n";
        }
        catch (const courier::OrderRuleException& error)
        {
            std::cout << "[catch OrderRuleException const&] " << error.what() << "\n";
        }
        catch (const courier::DeliveryException& error)
        {
            std::cout << "[catch DeliveryException const&] " << error.what() << "\n";
        }
        catch (const std::exception& error)
        {
            std::cout << "[catch std::exception const&] " << error.what() << "\n";
        }

        std::cout << "\n--- 3.5. Корректное завершение доставки (успешное действие) ---\n";
        try
        {
            heavyOrder.CompleteDelivery(true);
            heavyOrder.PrintOrderDetails();
        }
        catch (const courier::DeliveryException& error)
        {
            std::cout << "[catch DeliveryException const&] " << error.what() << "\n";
        }
        catch (const std::exception& error)
        {
            std::cout << "[catch std::exception const&] " << error.what() << "\n";
        }

        std::cout << "\n--- 3.6. Повторное назначение уже доставленного заказа (OrderRuleException) ---\n";
        try
        {
            heavyOrder.AssignCourier(autoCourier);
        }
        catch (const courier::OrderRuleException& error)
        {
            std::cout << "[catch OrderRuleException const&] " << error.what() << "\n";
        }
        catch (const courier::DeliveryException& error)
        {
            std::cout << "[catch DeliveryException const&] " << error.what() << "\n";
        }
        catch (const std::exception& error)
        {
            std::cout << "[catch std::exception const&] " << error.what() << "\n";
        }

        std::cout << "\n--- 3.7. Некорректные параметры в конструкторе Cargo (InvalidCargoException) ---\n";
        try
        {
            courier::Cargo badCargo{ "Битая посылка", -5.0, 100.0, false };
            std::cout << "[успех] Создан груз: " << badCargo.GetDescription() << "\n";
        }
        catch (const courier::InvalidCargoException& error)
        {
            std::cout << "[catch InvalidCargoException const&] " << error.what() << "\n";
        }
        catch (const std::logic_error& error)
        {
            std::cout << "[catch std::logic_error const&] " << error.what() << "\n";
        }
        catch (const std::exception& error)
        {
            std::cout << "[catch std::exception const&] " << error.what() << "\n";
        }

        std::cout << "\n--- Конец блока 3: уничтожение заказа и курьеров ---\n";
    }

    std::cout << "\n=========================================================\n";
    std::cout << "ИТОГО: создано заказов = " << courier::BaseOrder::GetCreatedCount()
        << ", последний номер = " << courier::BaseOrder::GetLastOrderId() << "\n";
    std::cout << "=========================================================\n";
    return 0;
}
