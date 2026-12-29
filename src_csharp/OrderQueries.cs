namespace CourierService;

public static class OrderQueries
{
    public static BaseOrder? FindOrder(IReadOnlyList<BaseOrder> orders, string deliveryAddress)
    {
        foreach (var order in orders)
        {
            if (order.DeliveryAddress == deliveryAddress)
            {
                return order;
            }
        }

        return null;
    }

    public static BaseOrder? FindOrder(IReadOnlyList<BaseOrder> orders, int orderId)
    {
        foreach (var order in orders)
        {
            if (order.OrderId == orderId)
            {
                return order;
            }
        }

        return null;
    }
}
