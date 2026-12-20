namespace CourierService;

public class StandardOrder : BaseOrder, ITrackable
{
    private readonly bool _isContactless;

    public StandardOrder()
        : base()
    {
        _isContactless = false;
        Console.WriteLine($"[Конструктор StandardOrder] Создан стандартный заказ №{OrderId} (конструктор по умолчанию)");
    }

    public StandardOrder(
        string deliveryAddress,
        string recipientName,
        string cargoDesc,
        double weight,
        double declaredValue,
        bool fragile,
        DeliveryZone zone,
        bool isContactless = false,
        ICostPolicy? costPolicy = null)
        : base(deliveryAddress, recipientName, cargoDesc, weight, declaredValue, fragile, zone,
            costPolicy ?? new StandardCostPolicy())
    {
        _isContactless = isContactless;
        Console.WriteLine($"[Конструктор StandardOrder] Создан стандартный заказ №{OrderId} (конструктор с параметрами)");
    }

    public StandardOrder(StandardOrder other)
        : base(other)
    {
        _isContactless = other._isContactless;
        Console.WriteLine($"[Конструктор копирования StandardOrder] Скопирован стандартный заказ №{OrderId} (поверхностная копия: зона общая с оригиналом)");
    }

    public bool IsContactless => _isContactless;

    public override string OrderType => "Стандартный";

    public override int DeliveryDays => 3;

    public bool IsTrackable => true;

    public StandardOrder ShallowCopy()
    {
        var copy = (StandardOrder)MemberwiseClone();
        Console.WriteLine("[StandardOrder] ShallowCopy() через MemberwiseClone(): зона общая с оригиналом");
        return copy;
    }

    public override string Describe()
    {
        return $"{base.Describe()}, бесконтактная доставка: {(_isContactless ? "да" : "нет")}";
    }

    public new string GetBindingInfo()
    {
        return "StandardOrder.GetBindingInfo() — метод наследника (скрывает невиртуальный метод базы)";
    }

    public string GetTrackingCode()
    {
        return $"STD-{OrderId}";
    }

    public string GetTrackingStatus()
    {
        return $"Стандартный заказ №{OrderId}, статус: {StatusText}, зона: {ZoneName}";
    }

    public override BaseOrder Clone()
    {
        var copy = (StandardOrder)MemberwiseClone();
        copy.Zone = CloneZone();
        Console.WriteLine($"[StandardOrder] Clone(): создана глубокая копия заказа №{copy.OrderId} (собственная зона: {copy.Zone.Name})");
        return copy;
    }
}
