namespace CourierService;

public interface ICostPolicy
{
    string Name { get; }

    double CalculateCost(double baseCost, double cargoWeight, bool isFragile, int priority);
}
