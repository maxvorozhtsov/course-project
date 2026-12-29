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

## Лабораторная работа № 7: Контейнеры, алгоритмы и лямбда-функции (C#)

- `DispatchService.cs`, `DeliveryTask.cs`, `Payment.cs`, `LateFeeCalculator.cs`:
  - `List<BaseOrder>` — заказы базового и производных классов; `Money[]` — фиксированные тарифы хранения; `LinkedList<string>` — очередь на выдачу; `SortedDictionary<string, Money>` — долги получателей по алфавиту; `ReadOnlySpan<Money>` — функция `TotalFees()` для массива и его части.
  - LINQ и методы коллекций: `Find`, `Contains`, `MinBy`, `MaxBy`, `ToList`, `Where`, `Select`, `Any`, `Sort`, `Remove`, `RemoveAll`; ленивый запрос `Where(...).Select(...)`.
  - `abstract record Payment` (`Cash`, `Card`, `Waiver`) и `switch`-выражения; `Func<int, Money>` в поле `LateFeeCalculator.Policy` с заменой лямбдой; захват переменной лямбдой (`limit` меняется после создания лямбды) и захват `this` в `CountOverdueTasks()`.
  - Обобщённый метод `PrintAll<T>()` как замена обобщённой лямбды C++.
- `OrderCatalog.cs`, `OrderQueries.cs` — ручные циклы заменены на `Sum`, `ToList`, `AddRange`, `FirstOrDefault`.
- `Program.cs` — демонстрация коллекций, LINQ, захвата переменных, вариантов, `Func<T, TResult>` и обобщённого метода.

### Сборка и запуск
```bash
dotnet build src_csharp
dotnet run --project src_csharp
```
