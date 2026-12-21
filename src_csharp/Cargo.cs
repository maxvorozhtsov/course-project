namespace CourierService;

public class Cargo
{
    private const string DefaultDescription = "Стандартная посылка";
    private const double DefaultWeight = 1.0;
    private const double DefaultValue = 100.0;

    private readonly string _description;
    private readonly double _weight;
    private double _declaredValue;
    private readonly bool _isFragile;
    private bool _isInTransit;

    public Cargo()
    {
        _description = DefaultDescription;
        _weight = DefaultWeight;
        _declaredValue = DefaultValue;
        _isFragile = false;
        Console.WriteLine($"[Конструктор Cargo] Создан груз по умолчанию: {_description}");
    }

    public Cargo(string description, double weight, double declaredValue, bool isFragile)
    {
        _description = description;
        _isFragile = isFragile;

        if (weight <= 0.0)
        {
            throw new ArgumentOutOfRangeException(nameof(weight), "Вес груза должен быть больше 0 кг.");
        }

        if (declaredValue < 0.0)
        {
            throw new ArgumentOutOfRangeException(nameof(declaredValue), "Объявленная ценность не может быть отрицательной.");
        }

        _weight = weight;
        _declaredValue = declaredValue;
        Console.WriteLine($"[Конструктор Cargo] Создан груз: \"{_description}\" ({_weight} кг)");
    }

    public string Description => _description;

    public double Weight => _weight;

    public double DeclaredValue => _declaredValue;

    public bool IsFragile => _isFragile;

    public void UpdateDeclaredValue(double newValue)
    {
        if (_isInTransit && newValue > _declaredValue)
        {
            throw new CargoRuleException($"Нельзя повысить объявленную ценность груза \"{_description}\", так как он уже в пути!");
        }

        if (newValue < 0.0)
        {
            throw new CargoRuleException("Ценность не может быть отрицательной.");
        }

        _declaredValue = newValue;
        Console.WriteLine($"[Cargo] Новая объявленная ценность груза \"{_description}\": {_declaredValue} руб.");
    }

    public void MarkAsInTransit()
    {
        _isInTransit = true;
    }

    public override string ToString()
    {
        return $"Груз: {_description} | Вес: {_weight} кг | Ценность: {_declaredValue} руб. | Хрупкий: {(_isFragile ? "Да" : "Нет")}";
    }
}
