namespace CourierService;

public sealed class CargoRuleException : DeliveryException
{
    public CargoRuleException(string message)
        : base(message)
    {
    }
}
