using static System.Math;

namespace CourierService;

public class StandardOrder : BaseOrder
{
    private bool _isContactless;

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
        bool isContactless = false)
        : base(deliveryAddress, recipientName, cargoDesc, weight, declaredValue, fragile, zone)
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

    public StandardOrder ShallowCopy()
    {
        var copy = (StandardOrder)MemberwiseClone();
        Console.WriteLine($"[StandardOrder] ShallowCopy() через MemberwiseClone(): зона общая с оригиналом");
        return copy;
    }

    public override double CalculateDeliveryCost()
    {
        var cost = BaseDeliveryCost();
        if (Cargo.IsFragile)
        {
            cost += 300.0;
        }

        if (_isContactless)
        {
            cost += 150.0;
        }

        return Round(cost, 2);
    }

    public override string Describe()
    {
        return $"{base.Describe()}, бесконтактная доставка: {(_isContactless ? "да" : "нет")}";
    }

    public override BaseOrder Clone()
    {
        var copy = (StandardOrder)MemberwiseClone();
        copy.Zone = CloneZone();
        Console.WriteLine($"[StandardOrder] Clone(): создана глубокая копия заказа №{copy.OrderId} (собственная зона: {copy.Zone.Name})");
        return copy;
    }
}
