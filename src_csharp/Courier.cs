namespace CourierService;

public class Courier
{
    public enum VehicleType
    {
        Foot,
        Bicycle,
        Motorcycle,
        Car
    }

    private const string DefaultName = "Неизвестный курьер";
    private const double DefaultCapacity = 10.0;

    private readonly string _name;
    private readonly VehicleType _vehicle;
    private readonly double _maxCapacity;
    private double _currentLoad;
    private bool _isShiftOpen;

    public Courier()
    {
        _name = DefaultName;
        _vehicle = VehicleType.Foot;
        _maxCapacity = DefaultCapacity;
        Console.WriteLine($"[Конструктор Courier] Создан курьер по умолчанию: {_name}");
    }

    public Courier(string name, VehicleType vehicle, double maxCapacity)
    {
        _name = name;
        _vehicle = vehicle;

        if (maxCapacity <= 0.0)
        {
            throw new ArgumentOutOfRangeException(nameof(maxCapacity), "Грузоподъёмность курьера должна быть больше 0 кг.");
        }

        _maxCapacity = maxCapacity;
        Console.WriteLine($"[Конструктор Courier] Нанят курьер: {_name} ({VehicleName}, макс. {_maxCapacity} кг)");
    }

    public string Name => _name;

    public VehicleType Vehicle => _vehicle;

    public double MaxCapacity => _maxCapacity;

    public double CurrentLoad => _currentLoad;

    public double AvailableCapacity => _maxCapacity - _currentLoad;

    public bool IsShiftOpen => _isShiftOpen;

    public string VehicleName => _vehicle switch
    {
        VehicleType.Foot => "Пеший",
        VehicleType.Bicycle => "Велосипед",
        VehicleType.Motorcycle => "Мотоцикл",
        VehicleType.Car => "Автомобиль",
        _ => "Неизвестно"
    };

    public void OpenShift()
    {
        if (_isShiftOpen)
        {
            throw new OrderRuleException($"У курьера {_name} уже открыта активная смена!");
        }

        _isShiftOpen = true;
        Console.WriteLine($"[Courier] Курьер {_name} открыл рабочую смену.");
    }

    public void CloseShift()
    {
        if (_currentLoad > 0.0)
        {
            throw new OrderRuleException($"Нельзя закрыть смену: у курьера {_name} ещё есть груз на руках ({_currentLoad} кг)!");
        }

        _isShiftOpen = false;
        Console.WriteLine($"[Courier] Курьер {_name} закрыл рабочую смену.");
    }

    public void AddLoad(double weight)
    {
        if (!_isShiftOpen)
        {
            throw new OrderRuleException($"Курьер {_name} не на смене!");
        }

        if (_currentLoad + weight > _maxCapacity)
        {
            throw new CourierOverloadException(
                $"Перегруз! Курьер {_name} ({VehicleName}) может взять ещё только {AvailableCapacity} кг, а груз весит {weight} кг.");
        }

        _currentLoad += weight;
        Console.WriteLine($"[Courier] Курьер {_name} принял груз ({weight} кг). Текущая загрузка: {_currentLoad}/{_maxCapacity} кг.");
    }

    public void RemoveLoad(double weight)
    {
        _currentLoad -= weight;
        if (_currentLoad < 0.0)
        {
            _currentLoad = 0.0;
        }
    }

    public override string ToString()
    {
        return $"Курьер: {_name} | Транспорт: {VehicleName} | Смена: {(_isShiftOpen ? "Открыта" : "Закрыта")} | Загрузка: {_currentLoad}/{_maxCapacity} кг";
    }
}
