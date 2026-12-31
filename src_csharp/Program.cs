using System.Globalization;
using System.Runtime.CompilerServices;
using System.Text;

namespace CourierService;

internal static class Program
{
    private static void Main()
    {
        Console.OutputEncoding = Encoding.UTF8;
        CultureInfo.CurrentCulture = CultureInfo.InvariantCulture;

        Console.WriteLine("=========================================================");
        Console.WriteLine("1. ДЕМОНСТРАЦИЯ ВРЕМЕНИ ЖИЗНИ (КОМПОЗИЦИЯ И АГРЕГАЦИЯ)");
        Console.WriteLine("=========================================================");

        var motoCourier = new Courier("Алексей", Courier.VehicleType.Motorcycle, 15.0);
        motoCourier.OpenShift();

        var autoCourier = new Courier("Дмитрий", Courier.VehicleType.Car, 100.0);
        autoCourier.OpenShift();

        {
            Console.WriteLine("\n--- Вход во вложенный блок (создание Заказа) ---");
            var heavyOrder = new Order(101, "ул. Ленина, 45, кв. 12", "Холодильник малый", 28.0, 25000.0, true);
            Console.WriteLine(heavyOrder);

            Console.WriteLine("\n--- Попытка нарушить правило перегруза ---");
            heavyOrder.AssignCourier(motoCourier);

            Console.WriteLine("\n--- Корректное назначение подходящему курьеру (Агрегация) ---");
            heavyOrder.AssignCourier(autoCourier);

            Console.WriteLine("\n--- Перевод в статус 'В пути' и попытка нарушить Правило №15 ---");
            heavyOrder.StartDelivery();
            heavyOrder.TryRaiseCargoValue(30000.0);

            Console.WriteLine("\n--- Попытка закрыть заказ без подтверждения получателя (Правило №6) ---");
            heavyOrder.CompleteDelivery(false);

            Console.WriteLine("\n--- Корректное вручение груза ---");
            heavyOrder.CompleteDelivery(true);
            Console.WriteLine(heavyOrder);

            Console.WriteLine("\n--- Выход из вложенного блока (заказ стал недостижим, но не уничтожен) ---");
        }

        Console.WriteLine("\n--- Проверка после выхода из блока (Агрегация) ---");
        Console.WriteLine("Заказ больше не используется, но курьеры продолжают жить:");
        Console.WriteLine($"[Проверка по ссылке] {autoCourier}");

        Console.WriteLine("\n=========================================================");
        Console.WriteLine("2. ССЫЛКИ И КОПИИ");
        Console.WriteLine("=========================================================");

        Console.WriteLine("\n--- Ссылка на один и тот же объект класса ---");
        var firstCargo = new Cargo("Хрупкий груз", 2.5, 1000.0, true);
        var secondCargo = firstCargo;
        Console.WriteLine("Изменяем объект через secondCargo...");
        secondCargo.UpdateDeclaredValue(2500.0);
        Console.WriteLine($"firstCargo:  {firstCargo}");
        Console.WriteLine($"secondCargo: {secondCargo}");
        Console.WriteLine($"ReferenceEquals(firstCargo, secondCargo): {ReferenceEquals(firstCargo, secondCargo)}");

        Console.WriteLine("\n--- Структура (struct): копирование значения ---");
        var firstMoney = new Money { Rubles = 150, Kopecks = 50 };
        var secondMoney = firstMoney;
        secondMoney.Rubles = 300;
        Console.WriteLine($"firstMoney:  {firstMoney}");
        Console.WriteLine($"secondMoney: {secondMoney}");

        Console.WriteLine("\n=========================================================");
        Console.WriteLine("3. ОСВОБОЖДЕНИЕ РЕСУРСА БЕЗ ДЕСТРУКТОРА (IDisposable + using)");
        Console.WriteLine("=========================================================");

        Console.WriteLine("\n--- Блок using гарантирует вызов Dispose при выходе ---");
        using (var log = new DeliveryLog("Доставка заказа №101"))
        {
            log.Write("Заказ №101 принят");
            log.Write("Курьер Дмитрий назначен на заказ №101");
            log.Write("Заказ №101 доставлен");
        }
        Console.WriteLine("После блока using: ресурс журнала освобождён, но объект ещё не обязательно уничтожен сборщиком мусора.");

        Console.WriteLine("\n=========================================================");
        Console.WriteLine("4. СБОРЩИК МУСОРА (WeakReference + GC.Collect)");
        Console.WriteLine("=========================================================");

        WeakReference<Cargo> watcher;
        {
            watcher = CreateTemporaryCargo();
            Console.WriteLine($"Внутри блока объект жив: {IsAlive(watcher)}");
        }

        Console.WriteLine($"После выхода из блока (до сборки мусора): {IsAlive(watcher)}");

        GC.Collect();
        GC.WaitForPendingFinalizers();
        GC.Collect();

        Console.WriteLine($"После GC.Collect(): объект жив: {IsAlive(watcher)}");
        Console.WriteLine(IsAlive(watcher)
            ? "WeakReference ещё указывает на объект."
            : "WeakReference пуста: объект уничтожен сборщиком мусора.");
    }

    [MethodImpl(MethodImplOptions.NoInlining)]
    private static WeakReference<Cargo> CreateTemporaryCargo()
    {
        var temporary = new Cargo("Списанный груз", 1.0, 0.0, false);
        return new WeakReference<Cargo>(temporary);
    }

    [MethodImpl(MethodImplOptions.NoInlining)]
    private static bool IsAlive(WeakReference<Cargo> watcher)
    {
        return watcher.TryGetTarget(out _);
    }
}
