namespace CourierService;

public sealed class StandardCostPolicy : ICostPolicy
{
    public string Name => "Стандартный тариф";

    public double CalculateCost(double baseCost, double cargoWeight, bool isFragile, int priority)
    {
        var cost = baseCost;
        if (isFragile)
        {
            cost += 300.0;
        }

        return cost;
    }
}
