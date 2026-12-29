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

        PrintSectionTitle("1. ПЕРЕГРУЗКА МЕТОДОВ: ПОИСК ЗАКАЗА ПО АДРЕСУ И НОМЕРУ");
        {
            OrderList orders = new()
            {
                new StandardOrder("ул. Ленина, 45, кв. 12", "Иванов И.И.", "Холодильник малый", 28.0, 25000.0, true,
                    new DeliveryZone("Зона A-1", 100.0), false),
                new ExpressOrder("пр. Мира, 10", "Петров П.П.", "Документы", 0.5, 500.0, false,
                    new DeliveryZone("Зона B-7", 140.0), 2),
                new PickupOrder("ул. Мира, 3", "Орлов О.О.", "Книги", 3.0, 1500.0, false,
                    new DeliveryZone("Зона P-1", 60.0), "Пункт выдачи №5"),
            };

            const string address = "ул. Ленина, 45, кв. 12";
            var expressId = orders[1].OrderId;
            WriteLine($"Ищем по адресу \"{address}\" — перегрузка FindOrder(orders, string):");
            var byAddress = OrderQueries.FindOrder(orders, address);
            if (byAddress is not null)
            {
                WriteLine($"  Найден заказ №{byAddress.OrderId} ({byAddress.OrderType}): {byAddress}");
            }

            WriteLine($"Ищем по номеру {expressId} — перегрузка FindOrder(orders, int):");
            var byId = OrderQueries.FindOrder(orders, expressId);
            if (byId is not null)
            {
                WriteLine($"  Найден заказ №{byId.OrderId} ({byId.OrderType}): {byId}");
            }

            WriteLine("\n--- Вывод через переопределённый ToString() (аналог operator<< в C++) ---");
            foreach (var order in orders)
            {
                WriteLine(order);
            }
        }

        PrintSectionTitle("2. ПЕРЕГРУЗКА ОПЕРАТОРОВ: MONEY, == / != / < / > ПОВЕРХ Equals И GetHashCode");
        {
            var dailyFine = Money.FromRubles(10);
            var deposit = Money.FromRubles(250, 50);
            var total = dailyFine * 12 + deposit;
            WriteLine($"dailyFine * 12 + deposit = {total}");
            WriteLine($"Money.FromRubles(10) == Money.FromRubles(10, 0): {Money.FromRubles(10) == Money.FromRubles(10, 0)}");
            WriteLine($"Money.FromRubles(10) != Money.FromRubles(10, 0): {Money.FromRubles(10) != Money.FromRubles(10, 0)}");
            WriteLine($"dailyFine < deposit: {dailyFine < deposit}");
            WriteLine($"deposit > dailyFine: {deposit > dailyFine}");
            WriteLine($"total.Equals(Money.FromRubles(370, 50)): {total.Equals(Money.FromRubles(370, 50))}");
            WriteLine($"total.GetHashCode() == Money.FromRubles(370, 50).GetHashCode(): {total.GetHashCode() == Money.FromRubles(370, 50).GetHashCode()}");
            WriteLine(OrderAudit.Describe(total));
        }

        PrintSectionTitle("3. ОБОБЩЁННЫЙ МЕТОД Percent<T> С ОГРАНИЧЕНИЕМ where T : INumber<T>");
        {
            WriteLine($"Percent(3, 12) [T = int] = {OrderMath.Percent(3, 12)}");
            WriteLine($"Percent(1.5, 6.0) [T = double] = {OrderMath.Percent(1.5, 6.0)}");
            WriteLine($"Percent(28.0, 100.0) [T = double] = {OrderMath.Percent(28.0, 100.0)}");
        }

        PrintSectionTitle("4. ОБОБЩЁННЫЙ КЛАСС OrderCatalog<T> С ОГРАНИЧЕНИЕМ where T : BaseOrder");
        {
            var standards = new OrderCatalog<StandardOrder>("Стандартные заказы");
            standards.Add(new StandardOrder("ул. Ленина, 45, кв. 12", "Иванов И.И.", "Холодильник малый", 28.0, 25000.0, true,
                new DeliveryZone("Зона A-1", 100.0), false));
            standards.Add(new StandardOrder("ул. Мира, 3", "Орлов О.О.", "Книги", 3.0, 1500.0, false,
                new DeliveryZone("Зона P-1", 60.0), true));

            var expressOrders = new OrderCatalog<ExpressOrder>("Экспресс-заказы");
            expressOrders.Add(new ExpressOrder("пр. Мира, 10", "Петров П.П.", "Документы", 0.5, 500.0, false,
                new DeliveryZone("Зона B-7", 140.0), 2));

            WriteLine($"Каталог StandardOrder: размер = {standards.Size}, суммарная стоимость = {standards.TotalCost()} руб.");
            WriteLine($"standards[0] как StandardOrder: {standards[0]} | бесконтактная доставка: {standards[0].IsContactless}");
            WriteLine($"Каталог ExpressOrder: размер = {expressOrders.Size}, суммарная стоимость = {expressOrders.TotalCost()} руб.");
            WriteLine($"expressOrders[0] как ExpressOrder: {expressOrders[0]} | приоритет: {expressOrders[0].Priority}");

            var allOrders = new OrderCatalog<BaseOrder>("Все заказы");
            allOrders.Add(new PickupOrder("ул. Мира, 3", "Орлов О.О.", "Книги", 3.0, 1500.0, false,
                new DeliveryZone("Зона P-1", 60.0), "Пункт выдачи №5"));

            allOrders.TakeAll(standards);
            allOrders.TakeAll(expressOrders);

            WriteLine($"После TakeAll<U>: allOrders.Size = {allOrders.Size}, standards.Size = {standards.Size}, expressOrders.Size = {expressOrders.Size}");
            WriteLine($"Суммарная стоимость allOrders = {allOrders.TotalCost()} руб.");
            foreach (var order in allOrders.Items)
            {
                WriteLine($"  {order}");
            }
        }

        PrintSectionTitle("5. ИТОГ");
        WriteLine($"Демонстрация using static System.Math: Round(PI, 3) = {Round(PI, 3)}");
    }
}
