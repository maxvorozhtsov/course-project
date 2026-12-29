namespace CourierService;

public class OrderRuleException : DeliveryException
{
    public OrderRuleException(string message)
        : base(message)
    {
    }
}
