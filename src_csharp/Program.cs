using System.Globalization;
using System.Text;
using static System.Console;
using static System.Math;
using OrderList = System.Collections.Generic.List<CourierService.BaseOrder>;

namespace CourierService;

internal static class Program
{
    private static void PrintSectionTitle(string title)
    {
        WriteLine();
        WriteLine("=========================================================");
        WriteLine(title);
        WriteLine("=========================================================");
    }

    private static void Main()
    {
        OutputEncoding = Encoding.UTF8;
        CultureInfo.CurrentCulture = CultureInfo.InvariantCulture;

        PrintSectionTitle("1. АБСТРАКТНЫЙ КЛАСС, НАСЛЕДНИКИ, КОНСТРУКТОРЫ И СТАТИЧЕСКИЕ ЧЛЕНЫ");
        WriteLine($"Статический счётчик до создания объектов: создано = {BaseOrder.GetCreatedCount()}, последний номер = {BaseOrder.GetLastOrderId()}");

        {
            WriteLine("\n--- Создание объектов разными конструкторами ---");
            var defaultOrder = new StandardOrder();

            var zoneA = new DeliveryZone("Зона A-1", 100.0);
            var zoneB = new DeliveryZone("Зона B-7", 140.0);

            var standard = new StandardOrder(
                "ул. Ленина, 45, кв. 12", "Иванов И.И.", "Холодильник малый", 28.0, 25000.0, true, zoneA, false);
            var express = new ExpressOrder(
                "пр. Мира, 10", "Петров П.П.", "Документы", 0.5, 500.0, false, zoneB, 2);

            WriteLine($"\nСтатический счётчик после создания: создано = {BaseOrder.GetCreatedCount()}, последний номер = {BaseOrder.GetLastOrderId()}");

            WriteLine("\n--- Полиморфный вызов через BaseOrder ---");
            OrderList orders = new() { defaultOrder, standard, express };
            foreach (var order in orders)
            {
                WriteLine($"{order.Describe()} | тип: {order.OrderType} | срок: {order.DeliveryDays} дн. | стоимость: {order.CalculateDeliveryCost()} руб.");
            }

            WriteLine("\n--- Передача текущего объекта (this) другому объекту ---");
            var tracker = new OrderTracker("Диспетчерская");
            standard.RegisterWith(tracker);
            express.RegisterWith(tracker);

            WriteLine("\n--- Строковые операции ---");
            var address = standard.DeliveryAddress;
            var label = standard.OrderType + " №" + standard.OrderId + " — " + address;
            WriteLine($"Конкатенация: {label}");
            var pos = address.IndexOf("Ленина", StringComparison.Ordinal);
            WriteLine($"Поиск IndexOf(\"Ленина\"): найдено = {pos >= 0}, позиция = {pos}");
            if (pos >= 0)
            {
                WriteLine($"Подстрока Substring(pos, 6): \"{address.Substring(pos, 6)}\"");
            }
            WriteLine($"Сравнение адреса ==: {address == "ул. Ленина, 45, кв. 12"}");

            WriteLine("\n--- Конец блока: объекты становятся недостижимыми (сборщик мусора) ---");
        }

        PrintSectionTitle("2. ПОВЕРХНОСТНАЯ И ГЛУБОКАЯ КОПИЯ, КЛОНИРОВАНИЕ (C#)");
        {
            WriteLine("\n--- 2.1. Поверхностная копия StandardOrder (MemberwiseClone) ---");
            var sharedZone = new DeliveryZone("Зона S-1", 120.0);
            var original = new StandardOrder(
                "ул. Строителей, 7", "Сидоров С.С.", "Телевизор", 10.0, 30000.0, true, sharedZone, false);
            var shallowCopy = original.ShallowCopy();

            WriteLine($"До изменения: зона оригинала = {original.ZoneName}, зона копии = {shallowCopy.ZoneName}");
            shallowCopy.RenameZone("Зона S-2 (изменена через копию)");
            WriteLine("После RenameZone через shallowCopy:");
            WriteLine($"  зона оригинала = {original.ZoneName}");
            WriteLine($"  зона копии     = {shallowCopy.ZoneName}");
            WriteLine($"  ID оригинала = {original.OrderId}, ID копии = {shallowCopy.OrderId}");

            WriteLine("\n--- 2.2. Глубокая копия ExpressOrder (конструктор копирования) ---");
            var deepZone = new DeliveryZone("Зона D-1", 130.0);
            var expressOrigin = new ExpressOrder(
                "ул. Гагарина, 12", "Кузнецов К.К.", "Ноутбук", 2.5, 80000.0, true, deepZone, 3);
            var deepCopy = new ExpressOrder(expressOrigin);

            WriteLine($"До изменения: зона оригинала = {expressOrigin.ZoneName}, зона глубокой копии = {deepCopy.ZoneName}");
            deepCopy.RenameZone("Зона D-2 (изменена через глубокую копию)");
            WriteLine("После RenameZone через deepCopy:");
            WriteLine($"  зона оригинала     = {expressOrigin.ZoneName}");
            WriteLine($"  зона глубокой копии = {deepCopy.ZoneName}");

            WriteLine("\n--- 2.3. Виртуальный Clone() через ссылку BaseOrder и сравнение Equals/GetHashCode ---");
            BaseOrder originalPtr = new StandardOrder(
                "ул. Мира, 3", "Орлов О.О.", "Книги", 3.0, 1500.0, false, new DeliveryZone("Зона C-1", 95.0), false);
            BaseOrder clonedPtr = originalPtr.Clone();

            WriteLine($"Оригинал: {originalPtr.Describe()}");
            WriteLine($"Клон:     {clonedPtr.Describe()}");
            WriteLine($"ReferenceEquals(оригинал, клон) = {ReferenceEquals(originalPtr, clonedPtr)}");
            WriteLine($"Equals(оригинал, клон) = {originalPtr.Equals(clonedPtr)}");
            WriteLine($"GetHashCode равны = {originalPtr.GetHashCode() == clonedPtr.GetHashCode()}");

            clonedPtr.RenameZone("Зона C-2 (изменена через клон)");
            WriteLine("После RenameZone через клон:");
            WriteLine($"  зона оригинала = {originalPtr.ZoneName}");
            WriteLine($"  зона клона     = {clonedPtr.ZoneName}");
            WriteLine($"  тип клона сохранён: {clonedPtr.OrderType}");

            WriteLine("\n--- 2.4. Демонстрация using static System.Math и псевдонима OrderList ---");
            WriteLine($"Round(PI, 3) = {Round(PI, 3)} (using static System.Math)");
            OrderList demoList = new() { originalPtr, clonedPtr };
            WriteLine($"В списке OrderList хранится полиморфных объектов: {demoList.Count}");
        }

        PrintSectionTitle("3. ИТОГ");
        WriteLine($"Создано заказов за программу = {BaseOrder.GetCreatedCount()}, последний номер = {BaseOrder.GetLastOrderId()}");
    }
}
