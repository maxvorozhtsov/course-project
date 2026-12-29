using System.Globalization;
using System.Text;
using static System.Console;
using static System.Math;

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

    private static void PrintAll<T>(string title, IEnumerable<T> items)
    {
        Write(title);
        Write(": ");
        foreach (var item in items)
        {
            Write($"{item}; ");
        }

        WriteLine();
    }

    private static void Main()
    {
        OutputEncoding = Encoding.UTF8;
        CultureInfo.CurrentCulture = CultureInfo.InvariantCulture;

        var service = new DispatchService();
        service.AddOrder(new StandardOrder(
            "ул. Ленина, 45, кв. 12", "Иванов И.И.", "Холодильник малый", 28.0, 25000.0, true,
            new DeliveryZone("Зона A-1", 100.0), false));
        service.AddOrder(new ExpressOrder(
            "пр. Мира, 10", "Петров П.П.", "Документы", 0.5, 500.0, false,
            new DeliveryZone("Зона B-7", 140.0), 2));
        service.AddOrder(new PickupOrder(
            "ул. Мира, 3", "Орлов О.О.", "Книги", 3.0, 1500.0, false,
            new DeliveryZone("Зона P-1", 60.0), "Пункт выдачи №5"));
        service.AddOrder(new ExpressOrder(
            "ул. Строителей, 7", "Сидорова А.А.", "Стекло", 2.0, 3000.0, true,
            new DeliveryZone("Зона B-7", 140.0), 3));

        PrintSectionTitle("1. КОНТЕЙНЕРЫ: List<T>, T[], LinkedList<T>, SortedDictionary, Span<T>");
        WriteLine($"List<BaseOrder> — заказы базового и производных классов: {service.Orders.Count}");
        foreach (var order in service.Orders)
        {
            WriteLine($"  {order}");
        }

        PrintAll("Money[] — тарифы хранения", service.StorageRates);

        service.EnqueuePickup("Иванов");
        service.EnqueuePickup("Петров");
        service.EnqueuePickup("Сидорова");
        PrintAll("LinkedList<string> — очередь на выдачу", service.PickupQueue);
        var removedFromQueue = service.RemoveFromQueue("Петров");
        WriteLine($"LinkedList.Contains/Remove: \"Петров\" удалён = {removedFromQueue}");
        PrintAll("LinkedList<string> после удаления", service.PickupQueue);

        service.AddDebt("Петров", Money.FromRubles(120));
        service.AddDebt("Иванов", Money.FromRubles(30));
        service.AddDebt("Сидорова", Money.FromRubles(15));
        service.AddDebt("Иванов", Money.FromRubles(20));
        WriteLine("SortedDictionary<string, Money> — долги получателей (по алфавиту):");
        foreach (var pair in service.Debts)
        {
            WriteLine($"  {pair.Key}: {pair.Value}");
        }

        WriteLine($"  Итого долгов: {service.TotalDebt()}");

        Money[] fees = { Money.FromRubles(120), Money.FromRubles(250, 50), Money.FromRubles(99, 99) };
        WriteLine($"Span<T> TotalFees: весь массив = {DispatchService.TotalFees(fees)}, "
            + $"первые два = {DispatchService.TotalFees(fees.AsSpan(0, 2))}, "
            + $"тарифы хранения = {DispatchService.TotalFees(service.StorageRatesSpan)}");

        PrintSectionTitle("2. АЛГОРИТМЫ И LINQ");
        var foundByAddress = service.FindByAddress("ул. Ленина, 45, кв. 12");
        WriteLine($"Find по адресу: {(foundByAddress is null ? "не найден" : $"№{foundByAddress.OrderId} ({foundByAddress.OrderType})")}");
        var foundById = service.FindById(foundByAddress?.OrderId ?? 0);
        WriteLine($"Find по номеру: {(foundById is null ? "не найден" : $"№{foundById.OrderId} ({foundById.OrderType})")}");

        var cheapest = service.CheapestOrder();
        var mostExpensive = service.MostExpensiveOrder();
        WriteLine($"MinBy: дешёвый заказ №{cheapest?.OrderId} = {cheapest?.CalculateDeliveryCost()} руб.; "
            + $"MaxBy: дорогой заказ №{mostExpensive?.OrderId} = {mostExpensive?.CalculateDeliveryCost()} руб.");

        service.SortByCostDescending();
        Write("List.Sort по стоимости (убывание): ");
        foreach (var order in service.Orders)
        {
            Write($"№{order.OrderId}={order.CalculateDeliveryCost()} руб.; ");
        }

        WriteLine();

        var expressOrders = service.OrdersByType("Экспресс");
        WriteLine($"Where(...).ToList() (Экспресс): {expressOrders.Count} заказ(ов): "
            + $"{string.Join(", ", expressOrders.Select(order => $"№{order.OrderId}"))}");

        WriteLine("Where + Select (ленивый запрос, получатели экспресса):");
        foreach (var name in service.ExpressRecipients())
        {
            WriteLine($"  {name}");
        }

        PrintAll("Select: стоимости заказов", service.CalculateAllCosts());
        WriteLine($"Any (есть хрупкий экспресс): {service.HasFragileExpress()}");

        service.AddTask(new DeliveryTask { Recipient = "Иванов", Cargo = "Материалы", OverdueDays = 0, Returned = true });
        service.AddTask(new DeliveryTask { Recipient = "Петров", Cargo = "Документы", OverdueDays = 12, Returned = false });
        service.AddTask(new DeliveryTask { Recipient = "Сидорова", Cargo = "Оборудование", OverdueDays = 40, Returned = false });
        service.AddTask(new DeliveryTask { Recipient = "Козлов", Cargo = "Книги", OverdueDays = 2, Returned = false });
        var archive = service.ArchiveTasks();
        WriteLine($"ToList (архив задач): {archive.Count} записей");
        service.RemoveReturnedTasks();
        WriteLine($"RemoveAll (возвращённые задачи): осталось {service.Tasks.Count}");
        foreach (var task in service.Tasks)
        {
            WriteLine($"  {task.Recipient}: {task.Cargo}, просрочка {task.OverdueDays} дн.");
        }

        PrintSectionTitle("3. ЗАХВАТ ПЕРЕМЕННОЙ В ЛЯМБДЕ");
        var limit = 10;
        Func<DeliveryTask, bool> isOverdue = task => task.OverdueDays > limit;
        WriteLine($"при limit = {limit}: просрочено > limit = {service.Tasks.Count(isOverdue)}");
        limit = 30;
        WriteLine($"после limit = {limit}: та же лямбда видит новое значение = {service.Tasks.Count(isOverdue)}");

        service.SetOverdueLimit(5);
        WriteLine($"лямбда в методе (захват this): просрочено > 5 дней = {service.CountOverdueTasks()}");
        service.SetOverdueLimit(20);
        WriteLine($"лямбда в методе (захват this): просрочено > 20 дней = {service.CountOverdueTasks()}");

        PrintSectionTitle("4. ВАРИАНТЫ: abstract record Payment + switch");
        var payments = new List<Payment>
        {
            new Cash(Money.FromRubles(120)),
            new Card(Money.FromRubles(400), "4421"),
            new Waiver("сотрудник"),
        };
        foreach (var payment in payments)
        {
            WriteLine($"  {DispatchService.DescribePayment(payment)}");
        }

        var paid = payments.Aggregate(Money.FromRubles(0), (sum, payment) => sum + DispatchService.PaidAmount(payment));
        WriteLine($"  Оплачено наличными и картой: {paid}");

        PrintSectionTitle("5. Func<T, TResult> В ПОЛЕ: ЗАМЕНА ПОВЕДЕНИЯ");
        var calculator = new LateFeeCalculator(days => Money.FromRubles(10) * days);
        WriteLine($"штраф 10 руб./день: 12 дней = {calculator.FeeFor(12)}");
        calculator.Policy = days =>
        {
            var fine = Money.FromRubles(5) * days;
            return fine > Money.FromRubles(100) ? Money.FromRubles(100) : fine;
        };
        WriteLine($"льготный (5 руб./день, не более 100): 12 дней = {calculator.FeeFor(12)}, 40 дней = {calculator.FeeFor(40)}");
        PrintAll("Select: штрафы по просроченным задачам", service.CalculateLateFees(calculator));

        service.RemovePickupOrders();
        WriteLine($"RemoveAll (удалены заказы самовывоза): осталось {service.Orders.Count} заказов");

        PrintSectionTitle("6. ОБОБЩЁННЫЙ МЕТОД PrintAll<T> (замена обобщённой лямбды)");
        PrintAll("Money[] тарифы", service.StorageRates);
        PrintAll("LinkedList<string> очередь", service.PickupQueue);
        PrintAll("List<Money> штрафы", service.CalculateLateFees(calculator));
        WriteLine($"using static System.Math: Round(PI, 3) = {Round(PI, 3)}");

        WriteLine();
        WriteLine("=========================================================");
        WriteLine("ГОТОВО: коллекции, LINQ, лямбды, варианты и Func<T, TResult>");
        WriteLine("=========================================================");
    }
}
