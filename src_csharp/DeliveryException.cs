namespace CourierService;

public class DeliveryException : Exception
{
    public DeliveryException(string message)
        : base(message)
    {
    }
}
