# Курсовая работа по программированию
Группа ПИ-52, студент - Ворожцов Максим. Тема: Система автоматизации работы курьерской службы.

## Лабораторная работа № 3: Умные указатели (C++)
Обычные указатели в `src_cpp/` заменены умными указателями (`unique_ptr`, `shared_ptr`, `weak_ptr`).

## Лабораторная работа № 4: Наследование (C++)
Иерархия заказов: абстрактный `BaseOrder`, наследники `StandardOrder`, `ExpressOrder`, тарифная зона `DeliveryZone`, трекер `OrderTracker`.

## Лабораторная работа № 5: Полиморфизм (C++)
- `ITrackable` (`trackable.hpp`) — интерфейс отслеживаемых заказов (только чисто виртуальные методы и виртуальный деструктор); реализован в `StandardOrder` и `ExpressOrder`, не реализован в `PickupOrder` (самовывоз).
- Множественное наследование: `StandardOrder`, `ExpressOrder` наследуют `BaseOrder` и `ITrackable`.
- Раннее/позднее связывание: невиртуальный `BaseOrder::GetBindingInfo()` и переопределённый виртуальный `Describe()`.
- Проверка типа: `dynamic_cast<ITrackable*>` в `main.cpp`.
- Конфигурирование поведения: интерфейс `ICostPolicy` (`cost_policy.hpp`) и реализации `StandardCostPolicy`, `ExpressCostPolicy`, `DiscountCostPolicy`; `BaseOrder` хранит `std::unique_ptr<ICostPolicy>`, статическая настройка через конструктор и динамическая через `SetCostPolicy()`.
- Исключения: иерархия `DeliveryException` (`exceptions.hpp`), `CourierOverloadException`, `OrderRuleException`, `CargoRuleException`, `ConfirmationRequiredException`, `InvalidCargoException`, `InvalidCourierException`; проверки правил в `Cargo`, `Courier`, `BaseOrder` создают исключения, `main.cpp` перехватывает их по `const&` от частного типа к общему.
- `PickupOrder` — третий наследник `BaseOrder` (самовывоз), не реализующий `ITrackable`.

### Сборка и запуск
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic src_cpp/*.cpp -o app
./app
```
