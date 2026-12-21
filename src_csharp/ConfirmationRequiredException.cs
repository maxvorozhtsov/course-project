namespace CourierService;

public sealed class ConfirmationRequiredException : DeliveryException
{
    public ConfirmationRequiredException(string message)
        : base(message)
    {
    }
}
