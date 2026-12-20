# Курсовая работа по программированию
Группа ПИ-52, студент - Ворожцов Максим. Тема: Система автоматизации работы курьерской службы.

## Лабораторная работа № 3: Язык с управляемой памятью (C#)

Часть 1 выполнена на C# в каталоге `src_csharp/`: классы `Cargo`, `Courier`, `Order`, `DeliveryLog` (`IDisposable` + `using`), `Money` (`struct`), демонстрация в `Program.cs`.

## Лабораторная работа № 4: Наследование (C#)

Иерархия классов в каталоге `src_csharp/`:

- `BaseOrder.cs` — абстрактный базовый класс: `abstract`-свойства и методы `OrderType`, `DeliveryDays`, `CalculateDeliveryCost()`, `Clone()`, виртуальный `Describe()`, `protected`-свойство `Zone` и `protected`-методы `Header()`, `CargoSummary()`, `CloneZone()`, статические счётчики и статический метод `NextOrderNumber()`, переопределённые `Equals()` и `GetHashCode()`.
- `StandardOrder.cs` — стандартный заказ: `override` с вызовом `base.Describe()`, поверхностная копия через `MemberwiseClone()` (`ShallowCopy()`), глубокая копия в `Clone()`.
- `ExpressOrder.cs` — `sealed`-класс экспресс-заказа: `override` без вызова `base.Describe()`, глубокий конструктор копирования и `Clone()`, `using static System.Math`.
- `DeliveryZone.cs` — тарифная зона (вложенный объект для копирования).
- `OrderTracker.cs` — приёмник заказов (передача `this`).
- `Program.cs` — демонстрация: полиморфный список `OrderList` (псевдоним `List<BaseOrder>`), `using static System.Console`/`Math`, копии, клонирование, `Equals`/`GetHashCode`.

### Сборка и запуск
```bash
dotnet build src_csharp
dotnet run --project src_csharp
```
