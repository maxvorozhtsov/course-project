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
            Console.WriteLine("[Ошибка Courier] Грузоподъёмность должна быть > 0. Установлено 10 кг.");
            _maxCapacity = DefaultCapacity;
        }
        else
        {
            _maxCapacity = maxCapacity;
        }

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

    public bool OpenShift()
    {
        if (_isShiftOpen)
        {
            Console.WriteLine($"[Отказ Courier] У курьера {_name} уже открыта активная смена!");
            return false;
        }

        _isShiftOpen = true;
        Console.WriteLine($"[Courier] Курьер {_name} открыл рабочую смену.");
        return true;
    }

    public void CloseShift()
    {
        if (_currentLoad > 0.0)
        {
            Console.WriteLine($"[Отказ Courier] Нельзя закрыть смену: у курьера {_name} ещё есть груз на руках ({_currentLoad} кг)!");
            return;
        }

        _isShiftOpen = false;
        Console.WriteLine($"[Courier] Курьер {_name} закрыл рабочую смену.");
    }

    public bool TryAddLoad(double weight)
    {
        if (!_isShiftOpen)
        {
            Console.WriteLine($"[Отказ Courier] Курьер {_name} не на смене!");
            return false;
        }

        if (_currentLoad + weight > _maxCapacity)
        {
            Console.WriteLine($"[Отказ Courier] Перегруз! Курьер {_name} ({VehicleName}) может взять ещё только {AvailableCapacity} кг, а груз весит {weight} кг.");
            return false;
        }

        _currentLoad += weight;
        Console.WriteLine($"[Courier] Курьер {_name} принял груз ({weight} кг). Текущая загрузка: {_currentLoad}/{_maxCapacity} кг.");
        return true;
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
