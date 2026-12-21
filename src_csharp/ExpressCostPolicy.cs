using static System.Math;

namespace CourierService;

public sealed class ExpressCostPolicy : ICostPolicy
{
    public string Name => "Экспресс-тариф";

    public double CalculateCost(double baseCost, double cargoWeight, bool isFragile, int priority)
    {
        var cost = baseCost * 1.5 + 500.0 * Max(priority, 1);
        if (isFragile)
        {
            cost += 200.0;
        }

        return Round(cost, 2);
    }
}
