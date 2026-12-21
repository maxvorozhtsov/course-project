# Курсовая работа по программированию
Группа ПИ-52, студент - Ворожцов Максим. Тема: Система автоматизации работы курьерской службы.

## Лабораторная работа № 3: Язык с управляемой памятью (C#)
Классы `Cargo`, `Courier`, `Order`, `DeliveryLog` (`IDisposable` + `using`), `Money` (`struct`), демонстрация в `Program.cs`.

## Лабораторная работа № 4: Наследование (C#)
Иерархия `BaseOrder` → `StandardOrder`, `ExpressOrder` (`sealed`), `DeliveryZone`, `OrderTracker`; `abstract`, `protected`, `: base(...)`, `override`/`base.Describe()`, `MemberwiseClone()`, `Equals`/`GetHashCode`, `using static`.

## Лабораторная работа № 5: Полиморфизм (C#)
- `ITrackable.cs` — интерфейс отслеживаемых заказов; реализован в `StandardOrder` и `ExpressOrder`, не реализован в `PickupOrder`.
- Множественное наследование: `StandardOrder : BaseOrder, ITrackable`, `ExpressOrder : BaseOrder, ITrackable`.
- Раннее/позднее связывание: невиртуальный `BaseOrder.GetBindingInfo()` и скрывающие его методы `new GetBindingInfo()` в наследниках против `override Describe()`.
- Проверка типа: `is` и `as` (`ITrackable`) в `Program.cs`.
- Стандартный интерфейс: `BaseOrder : IComparable<BaseOrder>`, сортировка списка заказов по адресу.
- Конфигурирование поведения: интерфейс `ICostPolicy` (`ICostPolicy.cs`) и реализации `StandardCostPolicy`, `ExpressCostPolicy`, `DiscountCostPolicy`; `BaseOrder` хранит `ICostPolicy`, статическая настройка через конструктор и динамическая через `SetCostPolicy()`.
- Исключения: `DeliveryException : Exception` и наследники `CourierOverloadException`, `OrderRuleException`, `CargoRuleException`, `ConfirmationRequiredException`; проверки правил в `Cargo`, `Courier`, `BaseOrder` создают исключения, `Program.cs` перехватывает их от частного типа к общему и демонстрирует блок `finally`.
- `PickupOrder.cs` — наследник `BaseOrder` (самовывоз), не реализующий `ITrackable`.

### Сборка и запуск
```bash
dotnet build src_csharp
dotnet run --project src_csharp
```
