namespace CourierService;

public sealed class CourierOverloadException : DeliveryException
{
    public CourierOverloadException(string message)
        : base(message)
    {
    }
}
