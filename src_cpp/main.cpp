#include "courier.hpp"
#include "order.hpp"

#include <array>
#include <clocale>
#include <iostream>
#include <memory>

namespace
{

    void InspectCourierByReference(const courier::Courier& courierRef)
    {
        std::cout << "[Проверка по ссылке] ";
        courierRef.PrintStatus();
    }

} // namespace

int main()
{
    std::setlocale(LC_ALL, "Russian");

    std::cout << "=========================================================\n";
    std::cout << "1. ДЕМОНСТРАЦИЯ ВРЕМЕНИ ЖИЗНИ (КОМПОЗИЦИЯ И АГРЕГАЦИЯ)\n";
    std::cout << "=========================================================\n";

    auto motoCourier = std::make_shared<courier::Courier>(
        "Алексей", courier::Courier::VehicleType::eMotorcycle, 15.0);
    motoCourier->OpenShift();

    auto autoCourier = std::make_shared<courier::Courier>(
        "Дмитрий", courier::Courier::VehicleType::eCar, 100.0);
    autoCourier->OpenShift();

    {
        std::cout << "\n--- Вход во вложенный блок (создание Заказа через std::make_unique) ---\n";
        auto heavyOrder = std::make_unique<courier::Order>(
            101, "ул. Ленина, 45, кв. 12", "Холодильник малый", 28.0, 25000.0, true);
        heavyOrder->PrintOrderDetails();

        std::cout << "\n--- Попытка нарушить правило перегруза ---\n";
        heavyOrder->AssignCourier(motoCourier);

        std::cout << "\n--- Корректное назначение подходящему курьеру (Агрегация) ---\n";
        heavyOrder->AssignCourier(autoCourier);
        std::cout << "Владельцев autoCourier (Order хранит weak_ptr): " << autoCourier.use_count() << "\n";

        std::cout << "\n--- Перевод в статус 'В пути' и попытка нарушить Правило №15 ---\n";
        heavyOrder->StartDelivery();
        heavyOrder->TryRaiseCargoValue(30000.0);

        std::cout << "\n--- Попытка закрыть заказ без подтверждения получателя (Правило №6) ---\n";
        heavyOrder->CompleteDelivery(false);

        std::cout << "\n--- Корректное вручение груза ---\n";
        heavyOrder->CompleteDelivery(true);
        heavyOrder->PrintOrderDetails();

        std::cout << "\n--- Выход из вложенного блока (уничтожение Заказа через unique_ptr) ---\n";
    }

    std::cout << "\n--- Проверка после уничтожения заказа (Агрегация) ---\n";
    std::cout << "Заказ уничтожен, но курьеры продолжают жить:\n";
    InspectCourierByReference(*autoCourier);

    std::cout << "\n=========================================================\n";
    std::cout << "2. ДЕМОНСТРАЦИЯ УМНЫХ УКАЗАТЕЛЕЙ\n";
    std::cout << "=========================================================\n";

    std::cout << "\n--- unique_ptr: объект уничтожается при выходе из блока ---\n";
    {
        auto dynamicCourier = std::make_unique<courier::Courier>(
            "Сергей", courier::Courier::VehicleType::eBicycle, 12.0);
        dynamicCourier->OpenShift();
        dynamicCourier->PrintStatus();

        std::cout << "Передаём владение через std::move...\n";
        auto owner = std::move(dynamicCourier);
        if (!dynamicCourier)
        {
            std::cout << "Исходный unique_ptr пуст: владение передано.\n";
        }
        owner->PrintStatus();

        std::cout << "--- Выход из блока: деструктор Courier сработает автоматически ---\n";
    }

    std::cout << "\n--- unique_ptr<Order[]>: динамический массив объектов ---\n";
    {
        constexpr int ORDER_ARRAY_SIZE = 2;
        auto orderArray = std::make_unique<courier::Order[]>(ORDER_ARRAY_SIZE);
        orderArray[0].PrintOrderDetails();
        orderArray[1].PrintOrderDetails();
        std::cout << "--- Выход из блока: оба заказа уничтожаются автоматически ---\n";
    }

    std::cout << "\n--- Массив unique_ptr: парк курьеров ---\n";
    {
        constexpr int STAFF_COUNT = 2;
        std::array<std::unique_ptr<courier::Courier>, STAFF_COUNT> courierFleet{};
        courierFleet[0] = std::make_unique<courier::Courier>(
            "Иван", courier::Courier::VehicleType::eCar, 150.0);
        courierFleet[1] = std::make_unique<courier::Courier>(
            "Елена", courier::Courier::VehicleType::eFoot, 8.0);

        for (const auto& courier : courierFleet)
        {
            courier->OpenShift();
            courier->PrintStatus();
        }
        std::cout << "--- Выход из блока: уникальные владельцы уничтожают курьеров ---\n";
    }

    std::cout << "\n--- shared_ptr: счётчик владельцев ---\n";
    {
        auto sharedCourier = std::make_shared<courier::Courier>(
            "Ольга", courier::Courier::VehicleType::eCar, 80.0);
        std::cout << "use_count после создания: " << sharedCourier.use_count() << "\n";
        {
            std::shared_ptr<courier::Courier> copy = sharedCourier;
            std::cout << "use_count после копирования: " << sharedCourier.use_count() << "\n";
            copy->OpenShift();
        }
        std::cout << "use_count после уничтожения копии: " << sharedCourier.use_count() << "\n";

        std::cout << "Сбрасываем последнего владельца через reset()...\n";
        sharedCourier.reset();
        std::cout << "После reset() указатель пуст, объект уничтожен.\n";
    }

    std::cout << "\n--- weak_ptr: наблюдение без владения ---\n";
    {
        auto observedCourier = std::make_shared<courier::Courier>(
            "Виктор", courier::Courier::VehicleType::eFoot, 5.0);
        observedCourier->OpenShift();

        std::weak_ptr<courier::Courier> watcher = observedCourier;
        auto order = std::make_unique<courier::Order>(
            202, "ул. Мира, 10", "Документы", 0.5, 500.0, false);
        order->AssignCourier(observedCourier);

        std::cout << "use_count курьера (weak_ptr счётчик не увеличивает): "
            << observedCourier.use_count() << "\n";
        if (auto locked = watcher.lock())
        {
            std::cout << "lock(): курьер " << locked->GetName() << " доступен.\n";
        }
        order->PrintOrderDetails();

        std::cout << "Уничтожаем последнего владельца observedCourier...\n";
        observedCourier.reset();

        if (auto locked = watcher.lock())
        {
            std::cout << "lock(): курьер " << locked->GetName() << " доступен.\n";
        }
        else
        {
            std::cout << "lock(): пустой указатель — курьер уничтожен.\n";
        }
        order->PrintOrderDetails();
        order->StartDelivery();
    }

    std::cout << "\n--- Завершение main (уничтожение shared_ptr курьеров) ---\n";
    return 0;
}
