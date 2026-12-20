using static System.Math;

namespace CourierService;

public sealed class ExpressOrder : BaseOrder
{
    private const int MinPriority = 1;
    private const int MaxPriority = 3;

    private int _priority;

    public ExpressOrder()
        : base()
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
        int priority = 1)
        : base(deliveryAddress, recipientName, cargoDesc, weight, declaredValue, fragile, zone)
    {
        _priority = Clamp(priority, MinPriority, MaxPriority);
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

    public override double CalculateDeliveryCost()
    {
        return Round(BaseDeliveryCost() * 1.5 + 500.0 * _priority, 2);
    }

    public override string Describe()
    {
        return $"{Header()}, {CargoSummary()}, приоритет: {_priority}, срок: {DeliveryDays} дн., стоимость: {CalculateDeliveryCost()} руб. (экспресс-тариф)";
    }

    public override BaseOrder Clone()
    {
        return new ExpressOrder(this);
    }
}
