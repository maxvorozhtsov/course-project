namespace CourierService;

public class DeliveryZone
{
    private const string DefaultName = "Стандартная зона";
    private const double DefaultRate = 100.0;

    private string _name;
    private double _baseRate;

    public DeliveryZone()
        : this(DefaultName, DefaultRate)
    {
    }

    public DeliveryZone(string name, double baseRate)
    {
        _name = string.IsNullOrWhiteSpace(name) ? DefaultName : name;
        _baseRate = baseRate > 0.0 ? baseRate : DefaultRate;
    }

    public DeliveryZone(DeliveryZone other)
        : this(other._name, other._baseRate)
    {
    }

    public string Name => _name;

    public double BaseRate => _baseRate;

    public void Rename(string newName)
    {
        if (!string.IsNullOrWhiteSpace(newName))
        {
            _name = newName;
        }
    }

    public double CalculateBaseCost(double weight)
    {
        return _baseRate * (weight > 0.0 ? weight : 1.0);
    }

    public override string ToString()
    {
        return $"{_name} (ставка {_baseRate} руб./кг)";
    }
}
