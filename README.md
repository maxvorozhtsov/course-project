# Курсовая работа по программированию
Группа ПИ-52, студент - Ворожцов Максим. Тема: Система автоматизации работы курьерской службы.

## Лабораторная работа № 3: Язык с управляемой памятью (C#)
Классы `Cargo`, `Courier`, `Order`, `DeliveryLog` (`IDisposable`), `Money` (`struct`), демонстрация GC.

## Лабораторная работа № 4: Наследование (C#)
Абстрактный `BaseOrder`, наследники `StandardOrder`, `ExpressOrder`, `DeliveryZone`, `OrderTracker`; свойства, `protected`, `override`, `sealed`, `MemberwiseClone`, `Equals`/`GetHashCode`, `using static`.

## Лабораторная работа № 5: Полиморфизм (C#)
Интерфейсы `ITrackable`, `ICostPolicy`; множественное наследование; `new`/`override`; `is`/`as`; `IComparable`; конфигурирование поведения; собственные исключения и `finally`.

## Лабораторная работа № 6: Статический полиморфизм (C#)

- `OrderQueries.cs` — перегрузка методов `FindOrder(orders, string deliveryAddress)` (поиск по адресу) и `FindOrder(orders, int orderId)` (поиск по номеру).
- `Money.cs` — значимый тип (`readonly struct`) денежной суммы: перегружены `+`, `*`, `==`, `!=`, `<`, `>` поверх `Equals` и `GetHashCode`; вывод через `ToString()`.
- `OrderAudit.cs` — пример доступа `internal` в пределах сборки (аналог `friend` в C++; дружественных функций в C# нет).
- `OrderMath.cs` — обобщённый метод `Percent<T>(T part, T whole) where T : INumber<T>` (.NET 7+).
- `OrderCatalog.cs` — обобщённый класс `OrderCatalog<T> where T : BaseOrder` с обычными методами (`Add`, `Size`, `Items`, индексатор, `TotalCost`, `ReleaseAll`) и обобщённым методом `TakeAll<U>(OrderCatalog<U> other) where U : T`; используется с типами `BaseOrder`, `StandardOrder`, `ExpressOrder`.
- `Program.cs` — демонстрация перегрузки, операторов, `internal`, обобщённого метода и обобщённого класса; вывод через переопределённый `ToString()`.

### Сборка и запуск
```bash
dotnet build src_csharp
dotnet run --project src_csharp
```
