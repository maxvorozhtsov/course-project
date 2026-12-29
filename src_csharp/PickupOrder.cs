namespace CourierService;

public sealed class PickupOrder : BaseOrder
{
    private const string DefaultPickupPoint = "Пункт выдачи №1";

    private readonly string _pickupPoint;

    public PickupOrder()
        : base()
    {
        _pickupPoint = DefaultPickupPoint;
        Console.WriteLine($"[Конструктор PickupOrder] Создан заказ самовывоза №{OrderId} (конструктор по умолчанию)");
    }

    public PickupOrder(
        string deliveryAddress,
        string recipientName,
        string cargoDesc,
        double weight,
        double declaredValue,
        bool fragile,
        DeliveryZone zone,
        string pickupPoint,
        ICostPolicy? costPolicy = null)
        : base(deliveryAddress, recipientName, cargoDesc, weight, declaredValue, fragile, zone,
            costPolicy ?? new StandardCostPolicy())
    {
        if (string.IsNullOrWhiteSpace(pickupPoint))
        {
            throw new OrderRuleException($"Не указан пункт выдачи для заказа самовывоза №{OrderId}.");
        }

        _pickupPoint = pickupPoint;
        Console.WriteLine($"[Конструктор PickupOrder] Создан заказ самовывоза №{OrderId} (пункт выдачи: {_pickupPoint})");
    }

    public PickupOrder(PickupOrder other)
        : base(other)
    {
        _pickupPoint = other._pickupPoint;
        Console.WriteLine($"[Конструктор копирования PickupOrder] Скопирован заказ самовывоза №{OrderId}");
    }

    public string PickupPoint => _pickupPoint;

    public override string OrderType => "Самовывоз";

    public override int DeliveryDays => 1;

    public override string Describe()
    {
        return $"{base.Describe()}, пункт выдачи: {_pickupPoint} (самовывоз)";
    }

    public new string GetBindingInfo()
    {
        return "PickupOrder.GetBindingInfo() — метод наследника (скрывает невиртуальный метод базы)";
    }

    public override BaseOrder Clone()
    {
        return new PickupOrder(this);
    }
}
