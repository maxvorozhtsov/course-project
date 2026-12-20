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

    private static void PrintTrackingInfo(ITrackable trackable)
    {
        WriteLine($"[ITrackable] Код: {trackable.GetTrackingCode()} | Статус: {trackable.GetTrackingStatus()}");
    }

    private static void TryTrack(BaseOrder order)
    {
        if (order is ITrackable trackable)
        {
            WriteLine($"[is] Заказ №{order.OrderId} ({order.OrderType}) реализует ITrackable.");
            PrintTrackingInfo(trackable);
        }
        else
        {
            WriteLine($"[is] Заказ №{order.OrderId} ({order.OrderType}) НЕ реализует ITrackable: только самовывоз.");
        }
    }

    private static void Main()
    {
        OutputEncoding = Encoding.UTF8;
        CultureInfo.CurrentCulture = CultureInfo.InvariantCulture;

        PrintSectionTitle("1. ИНТЕРФЕЙС ITrackable, МНОЖЕСТВЕННОЕ НАСЛЕДОВАНИЕ И СВЯЗЫВАНИЕ");
        {
            var zoneA = new DeliveryZone("Зона A-1", 100.0);
            var zoneB = new DeliveryZone("Зона B-7", 140.0);
            var zoneC = new DeliveryZone("Зона P-1", 60.0);

            OrderList orders = new()
            {
                new StandardOrder("ул. Ленина, 45, кв. 12", "Иванов И.И.", "Холодильник малый", 28.0, 25000.0, true, zoneA, false),
                new ExpressOrder("пр. Мира, 10", "Петров П.П.", "Документы", 0.5, 500.0, false, zoneB, 2),
                new PickupOrder("ул. Мира, 3", "Орлов О.О.", "Книги", 3.0, 1500.0, false, zoneC, "Пункт выдачи №5"),
            };

            WriteLine("\n--- Полиморфный список BaseOrder ---");
            foreach (var order in orders)
            {
                WriteLine($"[{order.OrderId}] {order.OrderType} | дней: {order.DeliveryDays} | стоимость: {order.CalculateDeliveryCost()} | тариф: {order.GetCostPolicyName()}");
            }

            WriteLine("\n--- Раннее и позднее связывание через BaseOrder ---");
            BaseOrder baseStandard = orders[0];
            var derivedStandard = (StandardOrder)orders[0];
            BaseOrder baseExpress = orders[1];
            BaseOrder basePickup = orders[2];

            WriteLine($"baseStandard.GetBindingInfo() [раннее, new в наследнике]: {baseStandard.GetBindingInfo()}");
            WriteLine($"baseStandard.Describe() [позднее, override]: {baseStandard.Describe()}");
            WriteLine($"derivedStandard.GetBindingInfo() [прямой вызов]: {derivedStandard.GetBindingInfo()}");
            WriteLine($"baseExpress.GetBindingInfo() [раннее]: {baseExpress.GetBindingInfo()}");
            WriteLine($"baseExpress.Describe() [позднее]: {baseExpress.Describe()}");
            WriteLine($"basePickup.GetBindingInfo() [раннее]: {basePickup.GetBindingInfo()}");
            WriteLine($"basePickup.Describe() [позднее]: {basePickup.Describe()}");

            WriteLine("\n--- Работа через интерфейс ITrackable без знания конкретных классов ---");
            PrintTrackingInfo((ITrackable)orders[0]);
            PrintTrackingInfo((ITrackable)orders[1]);

            WriteLine("\n--- Проверка типа: is и as ---");
            foreach (var order in orders)
            {
                TryTrack(order);
            }

            var pickupAsTrackable = orders[2] as ITrackable;
            var standardAsTrackable = orders[0] as ITrackable;
            WriteLine($"[as] PickupOrder as ITrackable = {(pickupAsTrackable is null ? "null" : "не null")}");
            WriteLine($"[as] StandardOrder as ITrackable = {(standardAsTrackable is null ? "null" : "не null")}");

            WriteLine("\n--- IComparable<BaseOrder>: сортировка списка по адресу ---");
            orders.Sort();
            foreach (var order in orders)
            {
                WriteLine($"  {order.OrderId} {order.OrderType} — {order.DeliveryAddress}");
            }

            WriteLine("\n--- Конец блока 1: объекты становятся недостижимыми (сборщик мусора) ---");
        }

        PrintSectionTitle("2. КОНФИГУРИРОВАНИЕ ПОВЕДЕНИЯ (ICostPolicy)");
        {
            var zone = new DeliveryZone("Зона C-1", 110.0);

            WriteLine("\n--- Статическое конфигурирование: политика передана в конструктор ---");
            var configured = new StandardOrder(
                "ул. Строителей, 7", "Сидоров С.С.", "Телевизор", 10.0, 30000.0, true, zone, false,
                new DiscountCostPolicy());
            WriteLine($"Заказ №{configured.OrderId} | тариф: {configured.GetCostPolicyName()} | стоимость: {configured.CalculateDeliveryCost()} руб.");
            WriteLine(configured.Describe());

            WriteLine("\n--- Динамическое конфигурирование: SetCostPolicy меняет поведение ---");
            configured.SetCostPolicy(new StandardCostPolicy());
            WriteLine($"После SetCostPolicy(StandardCostPolicy): тариф = {configured.GetCostPolicyName()} | стоимость = {configured.CalculateDeliveryCost()} руб.");

            configured.SetCostPolicy(new ExpressCostPolicy());
            WriteLine($"После SetCostPolicy(ExpressCostPolicy): тариф = {configured.GetCostPolicyName()} | стоимость = {configured.CalculateDeliveryCost()} руб.");
            WriteLine(configured.Describe());
        }

        PrintSectionTitle("3. ИСКЛЮЧЕНИЯ И БЛОК FINALLY");
        {
            var motoCourier = new Courier("Алексей", Courier.VehicleType.Motorcycle, 15.0);
            var autoCourier = new Courier("Дмитрий", Courier.VehicleType.Car, 100.0);
            motoCourier.OpenShift();
            autoCourier.OpenShift();

            var heavyOrder = new StandardOrder(
                "ул. Ленина, 45, кв. 12", "Иванов И.И.", "Холодильник малый", 28.0, 25000.0, true,
                new DeliveryZone("Зона A-1", 100.0), false);

            WriteLine("\n--- 3.1. Перегруз курьера: мотоциклист не берёт 28 кг ---");
            try
            {
                heavyOrder.AssignCourier(motoCourier);
                WriteLine($"[успех] Заказ №{heavyOrder.OrderId} назначен.");
            }
            catch (CourierOverloadException error)
            {
                WriteLine($"[catch CourierOverloadException] {error.Message}");
            }
            catch (DeliveryException error)
            {
                WriteLine($"[catch DeliveryException] {error.Message}");
            }
            catch (Exception error)
            {
                WriteLine($"[catch Exception] {error.Message}");
            }
            finally
            {
                WriteLine("[finally] Проверка назначения курьера завершена (выполняется при любом исходе).");
            }

            WriteLine("\n--- 3.2. Корректное назначение подходящему курьеру (успешное действие) ---");
            try
            {
                heavyOrder.AssignCourier(autoCourier);
                WriteLine($"[успех] Заказ №{heavyOrder.OrderId} назначен курьеру {autoCourier.Name}.");
            }
            catch (DeliveryException error)
            {
                WriteLine($"[catch DeliveryException] {error.Message}");
            }
            catch (Exception error)
            {
                WriteLine($"[catch Exception] {error.Message}");
            }
            finally
            {
                WriteLine("[finally] Назначение курьера обработано (finally после успеха).");
            }

            WriteLine("\n--- 3.3. Правило №15: запрет повышать ценность груза в пути ---");
            try
            {
                heavyOrder.StartDelivery();
                heavyOrder.RaiseCargoValue(30000.0);
            }
            catch (CargoRuleException error)
            {
                WriteLine($"[catch CargoRuleException] {error.Message}");
            }
            catch (DeliveryException error)
            {
                WriteLine($"[catch DeliveryException] {error.Message}");
            }
            catch (Exception error)
            {
                WriteLine($"[catch Exception] {error.Message}");
            }
            finally
            {
                WriteLine("[finally] Обработка повышения ценности завершена.");
            }

            WriteLine("\n--- 3.4. Правило №6: запрет закрытия без подтверждения получателя ---");
            try
            {
                heavyOrder.CompleteDelivery(false);
            }
            catch (ConfirmationRequiredException error)
            {
                WriteLine($"[catch ConfirmationRequiredException] {error.Message}");
            }
            catch (OrderRuleException error)
            {
                WriteLine($"[catch OrderRuleException] {error.Message}");
            }
            catch (DeliveryException error)
            {
                WriteLine($"[catch DeliveryException] {error.Message}");
            }
            catch (Exception error)
            {
                WriteLine($"[catch Exception] {error.Message}");
            }
            finally
            {
                WriteLine("[finally] Проверка подтверждения получателя завершена.");
            }

            WriteLine("\n--- 3.5. Корректное завершение доставки (успешное действие) ---");
            try
            {
                heavyOrder.CompleteDelivery(true);
                heavyOrder.PrintOrderDetails();
            }
            catch (DeliveryException error)
            {
                WriteLine($"[catch DeliveryException] {error.Message}");
            }
            catch (Exception error)
            {
                WriteLine($"[catch Exception] {error.Message}");
            }
            finally
            {
                WriteLine("[finally] Завершение доставки обработано.");
            }

            WriteLine("\n--- 3.6. Повторное назначение уже доставленного заказа ---");
            try
            {
                heavyOrder.AssignCourier(autoCourier);
            }
            catch (OrderRuleException error)
            {
                WriteLine($"[catch OrderRuleException] {error.Message}");
            }
            catch (DeliveryException error)
            {
                WriteLine($"[catch DeliveryException] {error.Message}");
            }
            catch (Exception error)
            {
                WriteLine($"[catch Exception] {error.Message}");
            }
            finally
            {
                WriteLine("[finally] Повторное назначение обработано.");
            }

            WriteLine("\n--- 3.7. Некорректный вес груза в конструкторе ---");
            try
            {
                var badCargo = new Cargo("Битая посылка", -5.0, 100.0, false);
                WriteLine($"[успех] Создан груз: {badCargo.Description}");
            }
            catch (ArgumentOutOfRangeException error)
            {
                WriteLine($"[catch ArgumentOutOfRangeException] {error.Message}");
            }
            catch (Exception error)
            {
                WriteLine($"[catch Exception] {error.Message}");
            }
        }

        PrintSectionTitle("4. ИТОГ");
        WriteLine($"Создано заказов за программу = {BaseOrder.GetCreatedCount()}, последний номер = {BaseOrder.GetLastOrderId()}");
        WriteLine($"Демонстрация using static System.Math: Round(PI, 3) = {Round(PI, 3)}");
    }
}
