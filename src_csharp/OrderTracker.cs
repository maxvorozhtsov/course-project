namespace CourierService;

public sealed class OrderTracker
{
    private readonly string _name;

    public OrderTracker(string name)
    {
        _name = name;
    }

    public void Accept(BaseOrder order)
    {
        Console.WriteLine($"[Трекер \"{_name}\"] Принят заказ №{order.OrderId} ({order.OrderType}): {order.Describe()}");
    }
}
