namespace CourierService;

public sealed class ExpressOrder : BaseOrder, ITrackable
{
    private const int MinPriority = 1;
    private const int MaxPriority = 3;

    private readonly int _priority;

    public ExpressOrder()
        : base(new ExpressCostPolicy())
    {
        _priority = MinPriority;
        Console.WriteLine($"[Конструктор ExpressOrder] Создан экспресс-заказ №{OrderId} (конструктор по умолчанию)");
    }

    public ExpressOrder(
        string deliveryAddress,
        string recipientName,
        string cargoDesc,
        double weight,
        double declaredValue,
        bool fragile,
        DeliveryZone zone,
        int priority = 1,
        ICostPolicy? costPolicy = null)
        : base(deliveryAddress, recipientName, cargoDesc, weight, declaredValue, fragile, zone,
            costPolicy ?? new ExpressCostPolicy())
    {
        _priority = Math.Clamp(priority, MinPriority, MaxPriority);
        Console.WriteLine($"[Конструктор ExpressOrder] Создан экспресс-заказ №{OrderId} (конструктор с параметрами, приоритет {_priority})");
    }

    public ExpressOrder(ExpressOrder other)
        : base(other)
    {
        _priority = other._priority;
        Zone = CloneZone();
        Console.WriteLine($"[Конструктор копирования ExpressOrder] Создана глубокая копия экспресс-заказа №{OrderId} (собственная зона: {Zone.Name})");
    }

    public int Priority => _priority;

    public override string OrderType => "Экспресс";

    public override int DeliveryDays => 1;

    public bool IsTrackable => true;

    public override string Describe()
    {
        return $"{Header()}, {CargoSummary()}, приоритет: {_priority}, срок: {DeliveryDays} дн., стоимость: {CalculateDeliveryCost()} руб., тариф: {GetCostPolicyName()}";
    }

    public new string GetBindingInfo()
    {
        return "ExpressOrder.GetBindingInfo() — метод наследника (скрывает невиртуальный метод базы)";
    }

    public string GetTrackingCode()
    {
        return $"EXP-{OrderId}";
    }

    public string GetTrackingStatus()
    {
        return $"Экспресс-заказ №{OrderId}, статус: {StatusText}, приоритет: {_priority}";
    }

    public override BaseOrder Clone()
    {
        return new ExpressOrder(this);
    }

    protected override int GetPriorityLevel()
    {
        return _priority;
    }
}
