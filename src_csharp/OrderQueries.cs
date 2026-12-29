namespace CourierService;

public static class OrderQueries
{
    public static BaseOrder? FindOrder(IReadOnlyList<BaseOrder> orders, string deliveryAddress)
    {
        return orders.FirstOrDefault(order => order.DeliveryAddress == deliveryAddress);
    }

    public static BaseOrder? FindOrder(IReadOnlyList<BaseOrder> orders, int orderId)
    {
        return orders.FirstOrDefault(order => order.OrderId == orderId);
    }
}
