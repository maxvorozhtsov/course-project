# Курсовая работа по программированию
Группа ПИ-52, студент - Ворожцов Максим. Тема: Система автоматизации работы курьерской службы.

## Лабораторная работа № 3: Умные указатели (C++)

Обычные указатели в `src_cpp/` заменены умными указателями: объекты создаются через `std::make_unique` и `std::make_shared`, массив — `std::array<std::unique_ptr<...>>`, наблюдатель — `std::weak_ptr`.

## Лабораторная работа № 4: Наследование (C++)

Иерархия заказов в каталоге `src_cpp/`:

- `BaseOrder` (`base_order.hpp`, `base_order.cpp`) — абстрактный базовый класс: поля, чисто виртуальные `CalculateDeliveryCost()`, `GetDeliveryDays()`, `GetOrderType()`, `Clone()`, виртуальный деструктор, `protected`-методы `Header()`, `CargoSummary()`, `CloneZone()`, `ReplaceZone()`, `BaseDeliveryCost()`; статические счётчики номеров заказов.
- `StandardOrder` (`standard_order.hpp`, `standard_order.cpp`) — стандартный заказ; `Describe()` вызывает `BaseOrder::Describe()`, копирование поверхностное (`std::shared_ptr<DeliveryZone>`), `Clone()` создаёт глубокую копию.
- `ExpressOrder` (`express_order.hpp`, `express_order.cpp`) — `final`-класс экспресс-заказа; `Describe()` полностью заменяет базовую версию, глубокое копирование в конструкторе копирования и `operator=`, `Clone()` возвращает `std::unique_ptr<BaseOrder>`.
- `DeliveryZone` (`delivery_zone.hpp`, `delivery_zone.cpp`) — тарифная зона (вложенный объект для демонстрации поверхностной и глубокой копии).
- `OrderTracker` (`order_tracker.hpp`, `order_tracker.cpp`) — приёмник заказов (передача `*this` другому объекту).
- `Cargo`, `Courier` — композиция и агрегация из предыдущих работ.

### Сборка и запуск
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic src_cpp/*.cpp -o app
./app
```
