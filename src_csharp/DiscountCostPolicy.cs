namespace CourierService;

public sealed class DiscountCostPolicy : ICostPolicy
{
    public string Name => "Льготный тариф (-20%)";

    public double CalculateCost(double baseCost, double cargoWeight, bool isFragile, int priority)
    {
        return baseCost * 0.8;
    }
}
