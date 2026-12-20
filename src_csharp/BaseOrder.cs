namespace CourierService;

public abstract class BaseOrder
{
    public enum OrderStatus
    {
        Accepted,
        Assigned,
        InTransit,
        Delivered
    }

    private const string DefaultAddress = "Не указан";
    private const string DefaultRecipient = "Получатель не указан";

    private static int _lastOrderId = 1000;
    private static int _createdCount;

    private readonly int _orderId;
    private readonly string _deliveryAddress;
    private readonly string _recipientName;
    private readonly Cargo _cargo;
    private OrderStatus _status;
    private Courier? _courier;

    protected BaseOrder()
        : this(DefaultAddress, DefaultRecipient, "Стандартная посылка", 1.0, 100.0, false, new DeliveryZone())
    {
    }

    protected BaseOrder(
        string deliveryAddress,
        string recipientName,
        string cargoDesc,
        double weight,
        double declaredValue,
        bool fragile,
        DeliveryZone zone)
    {
        _orderId = NextOrderNumber();
        ++_createdCount;
        _deliveryAddress = deliveryAddress;
        _recipientName = recipientName;
        _cargo = new Cargo(cargoDesc, weight, declaredValue, fragile);
        Zone = zone;
        Console.WriteLine($"[Конструктор BaseOrder] Создана базовая часть заказа №{_orderId} (получатель: {_recipientName}, зона: {Zone.Name})");
    }

    protected BaseOrder(BaseOrder other)
    {
        _orderId = other._orderId;
        _deliveryAddress = other._deliveryAddress;
        _recipientName = other._recipientName;
        _cargo = other._cargo;
        _status = other._status;
        _courier = other._courier;
        Zone = other.Zone;
        Console.WriteLine($"[Конструктор копирования BaseOrder] Скопирована базовая часть заказа №{_orderId}");
    }

    // protected-свойство: нужно наследникам для копирования и описания, но недоступно снаружи
    protected DeliveryZone Zone { get; set; }

    protected Cargo Cargo => _cargo;

    public int OrderId => _orderId;

    public string DeliveryAddress => _deliveryAddress;

    public string RecipientName => _recipientName;

    public string ZoneName => Zone.Name;

    public string StatusText => _status switch
    {
        OrderStatus.Accepted => "Принят",
        OrderStatus.Assigned => "Назначен",
        OrderStatus.InTransit => "В пути",
        OrderStatus.Delivered => "Доставлен",
        _ => "Неизвестно"
    };

    public static int GetCreatedCount()
    {
        return _createdCount;
    }

    public static int GetLastOrderId()
    {
        return _lastOrderId;
    }

    protected static int NextOrderNumber()
    {
        return ++_lastOrderId;
    }

    public abstract string OrderType { get; }

    public abstract int DeliveryDays { get; }

    public abstract double CalculateDeliveryCost();

    public virtual string Describe()
    {
        return $"{Header()}, {CargoSummary()}, срок: {DeliveryDays} дн., стоимость: {CalculateDeliveryCost()} руб.";
    }

    public abstract BaseOrder Clone();

    public bool RenameZone(string newName)
    {
        if (string.IsNullOrWhiteSpace(newName))
        {
            return false;
        }

        Zone.Rename(newName);
        return true;
    }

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

        if (!courier.TryAddLoad(Cargo.Weight))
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
        Cargo.MarkAsInTransit();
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
        _courier?.RemoveLoad(Cargo.Weight);
        Console.WriteLine($"[Order] Заказ №{_orderId} успешно ДОСТАВЛЕН по адресу: {_deliveryAddress}");
        return true;
    }

    public bool TryRaiseCargoValue(double newValue)
    {
        return Cargo.UpdateDeclaredValue(newValue);
    }

    public void RegisterWith(OrderTracker tracker)
    {
        tracker.Accept(this);
    }

    public void PrintOrderDetails()
    {
        var courierName = _courier?.Name ?? "Не назначен";
        Console.WriteLine($"=== Заказ №{_orderId} [{StatusText}] ===");
        Console.WriteLine($"  {Describe()}");
        Console.WriteLine($"  Курьер: {courierName}");
    }

    public override bool Equals(object? obj)
    {
        if (ReferenceEquals(this, obj))
        {
            return true;
        }

        if (obj is not BaseOrder other)
        {
            return false;
        }

        return OrderType == other.OrderType
            && _deliveryAddress == other._deliveryAddress
            && _recipientName == other._recipientName
            && _cargo.Description == other._cargo.Description
            && _cargo.Weight.Equals(other._cargo.Weight)
            && _cargo.DeclaredValue.Equals(other._cargo.DeclaredValue)
            && _cargo.IsFragile == other._cargo.IsFragile
            && Zone.Name == other.Zone.Name;
    }

    public override int GetHashCode()
    {
        return HashCode.Combine(OrderType, _deliveryAddress, _recipientName, _cargo.Description, _cargo.Weight, Zone.Name);
    }

    protected string Header()
    {
        return $"Заказ №{_orderId} ({OrderType}) для {_recipientName}, адрес: {_deliveryAddress}, зона: {Zone.Name}";
    }

    protected string CargoSummary()
    {
        return $"груз: \"{_cargo.Description}\", вес: {_cargo.Weight} кг, ценность: {_cargo.DeclaredValue} руб., хрупкий: {(_cargo.IsFragile ? "да" : "нет")}";
    }

    protected double BaseDeliveryCost()
    {
        return Zone.CalculateBaseCost(Cargo.Weight);
    }

    protected DeliveryZone CloneZone()
    {
        return new DeliveryZone(Zone);
    }
}
