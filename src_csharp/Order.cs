namespace CourierService;

public class Order
{
    public enum OrderStatus
    {
        Accepted,
        Assigned,
        InTransit,
        Delivered
    }

    private const string DefaultAddress = "Не указан";

    private readonly uint _orderId;
    private readonly string _deliveryAddress;
    private OrderStatus _status;
    private readonly Cargo _cargo;
    private Courier? _courier;

    public Order()
    {
        _orderId = 0;
        _deliveryAddress = DefaultAddress;
        _status = OrderStatus.Accepted;
        _cargo = new Cargo();
        Console.WriteLine("[Конструктор Order] Создан пустой заказ №0");
    }

    public Order(uint id, string address, string cargoDescription, double weight, double declaredValue, bool isFragile)
    {
        _orderId = id;
        _deliveryAddress = address;
        _status = OrderStatus.Accepted;
        _cargo = new Cargo(cargoDescription, weight, declaredValue, isFragile);
        Console.WriteLine($"[Конструктор Order] Оформлен заказ №{_orderId} по адресу: {_deliveryAddress}");
    }

    public uint OrderId => _orderId;

    public OrderStatus Status => _status;

    public string StatusText => _status switch
    {
        OrderStatus.Accepted => "Принят",
        OrderStatus.Assigned => "Назначен",
        OrderStatus.InTransit => "В пути",
        OrderStatus.Delivered => "Доставлен",
        _ => "Неизвестно"
    };

    public bool AssignCourier(Courier? courier)
    {
        if (courier is null)
        {
            Console.WriteLine("[Отказ Order] Передана пустая ссылка на курьера.");
            return false;
        }

        if (_status != OrderStatus.Accepted)
        {
            Console.WriteLine($"[Отказ Order] Заказ №{_orderId} нельзя назначить, его текущий статус: {StatusText}");
            return false;
        }

        if (!courier.TryAddLoad(_cargo.Weight))
        {
            Console.WriteLine($"[Order] Назначение заказа №{_orderId} курьеру {courier.Name} отклонено.");
            return false;
        }

        _courier = courier;
        _status = OrderStatus.Assigned;
        Console.WriteLine($"[Order] Заказ №{_orderId} успешно назначен курьеру {_courier.Name}.");
        return true;
    }

    public bool StartDelivery()
    {
        if (_status != OrderStatus.Assigned || _courier is null)
        {
            Console.WriteLine($"[Отказ Order] Нельзя начать доставку заказа №{_orderId}: не назначен курьер.");
            return false;
        }

        _status = OrderStatus.InTransit;
        _cargo.MarkAsInTransit();
        Console.WriteLine($"[Order] Заказ №{_orderId} передан курьеру и теперь В ПУТИ.");
        return true;
    }

    public bool CompleteDelivery(bool recipientConfirmed)
    {
        if (_status != OrderStatus.InTransit)
        {
            Console.WriteLine($"[Отказ Order] Нельзя завершить заказ №{_orderId}, так как он не в пути.");
            return false;
        }

        if (!recipientConfirmed)
        {
            Console.WriteLine($"[Отказ Order] Нельзя закрыть заказ №{_orderId} без подтверждения получения от адресата!");
            return false;
        }

        _status = OrderStatus.Delivered;
        _courier?.RemoveLoad(_cargo.Weight);

        Console.WriteLine($"[Order] Заказ №{_orderId} успешно ДОСТАВЛЕН по адресу: {_deliveryAddress}");
        return true;
    }

    public bool TryRaiseCargoValue(double newValue)
    {
        return _cargo.UpdateDeclaredValue(newValue);
    }

    public override string ToString()
    {
        var courierName = _courier?.Name ?? "Не назначен";
        return $"=== Заказ №{_orderId} [{StatusText}] ===\n"
            + $"  Адрес: {_deliveryAddress}\n"
            + $"  Курьер: {courierName}\n"
            + $"  {_cargo}";
    }
}
