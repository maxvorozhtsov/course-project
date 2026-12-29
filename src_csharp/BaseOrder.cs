using static System.Math;

namespace CourierService;

public abstract class BaseOrder : IComparable<BaseOrder>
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
    private ICostPolicy _costPolicy;

    protected BaseOrder(ICostPolicy? defaultPolicy = null)
        : this(DefaultAddress, DefaultRecipient, "Стандартная посылка", 1.0, 100.0, false,
            new DeliveryZone(), defaultPolicy ?? new StandardCostPolicy())
    {
    }

    protected BaseOrder(
        string deliveryAddress,
        string recipientName,
        string cargoDesc,
        double weight,
        double declaredValue,
        bool fragile,
        DeliveryZone zone,
        ICostPolicy? costPolicy = null)
    {
        _orderId = NextOrderNumber();
        ++_createdCount;
        _deliveryAddress = deliveryAddress;
        _recipientName = recipientName;
        _cargo = new Cargo(cargoDesc, weight, declaredValue, fragile);
        _costPolicy = costPolicy ?? new StandardCostPolicy();
        Zone = zone;
        Console.WriteLine($"[Конструктор BaseOrder] Создана базовая часть заказа №{_orderId} (получатель: {_recipientName}, зона: {Zone.Name}, тариф: {_costPolicy.Name})");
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
        _costPolicy = other._costPolicy;
        Console.WriteLine($"[Конструктор копирования BaseOrder] Скопирована базовая часть заказа №{_orderId}");
    }

    protected DeliveryZone Zone { get; set; }

    protected Cargo Cargo => _cargo;

    public int OrderId => _orderId;

    public string DeliveryAddress => _deliveryAddress;

    public string RecipientName => _recipientName;

    public bool IsFragile => _cargo.IsFragile;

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

    public string GetCostPolicyName()
    {
        return _costPolicy.Name;
    }

    public void SetCostPolicy(ICostPolicy policy)
    {
        if (policy is null)
        {
            throw new OrderRuleException("Нельзя установить пустую политику стоимости.");
        }

        _costPolicy = policy;
    }

    public string GetBindingInfo()
    {
        return "BaseOrder.GetBindingInfo() — невиртуальный метод базового класса (раннее связывание)";
    }

    public double CalculateDeliveryCost()
    {
        return Round(_costPolicy.CalculateCost(BaseDeliveryCost(), Cargo.Weight, Cargo.IsFragile, GetPriorityLevel()), 2);
    }

    public virtual string Describe()
    {
        return $"{Header()}, {CargoSummary()}, срок: {DeliveryDays} дн., стоимость: {CalculateDeliveryCost()} руб., тариф: {GetCostPolicyName()}";
    }

    public abstract string OrderType { get; }

    public abstract int DeliveryDays { get; }

    public abstract BaseOrder Clone();

    public int CompareTo(BaseOrder? other)
    {
        if (other is null)
        {
            return 1;
        }

        var byAddress = string.Compare(_deliveryAddress, other._deliveryAddress, StringComparison.CurrentCulture);
        return byAddress != 0 ? byAddress : _orderId.CompareTo(other._orderId);
    }

    public void RenameZone(string newName)
    {
        if (string.IsNullOrWhiteSpace(newName))
        {
            throw new OrderRuleException($"Нельзя переименовать зону заказа №{_orderId}: пустое имя зоны.");
        }

        Zone.Rename(newName);
    }

    public void AssignCourier(Courier? courier)
    {
        if (courier is null)
        {
            throw new OrderRuleException("Передана пустая ссылка на курьера.");
        }

        if (_status != OrderStatus.Accepted)
        {
            throw new OrderRuleException($"Заказ №{_orderId} нельзя назначить, его текущий статус: {StatusText}");
        }

        courier.AddLoad(Cargo.Weight);
        _courier = courier;
        _status = OrderStatus.Assigned;
        Console.WriteLine($"[Order] Заказ №{_orderId} успешно назначен курьеру {_courier.Name}.");
    }

    public void StartDelivery()
    {
        if (_status != OrderStatus.Assigned || _courier is null)
        {
            throw new OrderRuleException($"Нельзя начать доставку заказа №{_orderId}: не назначен курьер.");
        }

        _status = OrderStatus.InTransit;
        Cargo.MarkAsInTransit();
        Console.WriteLine($"[Order] Заказ №{_orderId} передан курьеру и теперь В ПУТИ.");
    }

    public void CompleteDelivery(bool recipientConfirmed)
    {
        if (_status != OrderStatus.InTransit)
        {
            throw new OrderRuleException($"Нельзя завершить заказ №{_orderId}, так как он не в пути.");
        }

        if (!recipientConfirmed)
        {
            throw new ConfirmationRequiredException($"Нельзя закрыть заказ №{_orderId} без подтверждения получения от адресата!");
        }

        if (_courier is null)
        {
            throw new OrderRuleException($"Курьер заказа №{_orderId} недоступен.");
        }

        _courier.RemoveLoad(Cargo.Weight);
        _status = OrderStatus.Delivered;
        Console.WriteLine($"[Order] Заказ №{_orderId} успешно ДОСТАВЛЕН по адресу: {_deliveryAddress}");
    }

    public void RaiseCargoValue(double newValue)
    {
        Cargo.UpdateDeclaredValue(newValue);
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

    public override string ToString()
    {
        return Describe();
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
            && Zone.Name == other.Zone.Name
            && GetCostPolicyName() == other.GetCostPolicyName();
    }

    public override int GetHashCode()
    {
        return HashCode.Combine(OrderType, _deliveryAddress, _recipientName, _cargo.Description, _cargo.Weight, Zone.Name, GetCostPolicyName());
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

    protected virtual int GetPriorityLevel()
    {
        return 0;
    }

    protected static int NextOrderNumber()
    {
        return ++_lastOrderId;
    }
}
