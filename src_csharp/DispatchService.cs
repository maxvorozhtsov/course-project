namespace CourierService;

public sealed class DispatchService
{
    private readonly List<BaseOrder> _orders = new();
    private readonly LinkedList<string> _pickupQueue = new();
    private readonly SortedDictionary<string, Money> _debts = new();
    private readonly Money[] _storageRates =
    {
        Money.FromRubles(50),
        Money.FromRubles(100),
        Money.FromRubles(150),
    };
    private readonly List<DeliveryTask> _tasks = new();
    private int _overdueLimitDays = 5;

    public IReadOnlyList<BaseOrder> Orders => _orders;

    public IReadOnlyList<DeliveryTask> Tasks => _tasks;

    public LinkedList<string> PickupQueue => _pickupQueue;

    public SortedDictionary<string, Money> Debts => _debts;

    public IReadOnlyList<Money> StorageRates => _storageRates;

    public ReadOnlySpan<Money> StorageRatesSpan => _storageRates;

    public void AddOrder(BaseOrder order)
    {
        ArgumentNullException.ThrowIfNull(order);
        _orders.Add(order);
    }

    public BaseOrder? FindByAddress(string deliveryAddress)
    {
        return _orders.Find(order => order.DeliveryAddress == deliveryAddress);
    }

    public BaseOrder? FindById(int orderId)
    {
        return _orders.Find(order => order.OrderId == orderId);
    }

    public BaseOrder? CheapestOrder()
    {
        return _orders.MinBy(order => order.CalculateDeliveryCost());
    }

    public BaseOrder? MostExpensiveOrder()
    {
        return _orders.MaxBy(order => order.CalculateDeliveryCost());
    }

    public bool HasFragileExpress()
    {
        return _orders.Any(order => order.OrderType == "Экспресс" && order.IsFragile);
    }

    public List<BaseOrder> OrdersByType(string orderType)
    {
        return _orders.Where(order => order.OrderType == orderType).ToList();
    }

    public List<double> CalculateAllCosts()
    {
        return _orders.Select(order => order.CalculateDeliveryCost()).ToList();
    }

    public IEnumerable<string> ExpressRecipients()
    {
        return _orders
            .Where(order => order.OrderType == "Экспресс")
            .Select(order => order.RecipientName);
    }

    public void SortByCostDescending()
    {
        _orders.Sort((left, right) => right.CalculateDeliveryCost().CompareTo(left.CalculateDeliveryCost()));
    }

    public void RemovePickupOrders()
    {
        _orders.RemoveAll(order => order.OrderType == "Самовывоз");
    }

    public void EnqueuePickup(string recipient)
    {
        _pickupQueue.AddLast(recipient);
    }

    public bool RemoveFromQueue(string recipient)
    {
        if (!_pickupQueue.Contains(recipient))
        {
            return false;
        }

        _pickupQueue.Remove(recipient);
        return true;
    }

    public void AddDebt(string recipient, Money amount)
    {
        _debts[recipient] = _debts.TryGetValue(recipient, out var current) ? current + amount : amount;
    }

    public Money TotalDebt()
    {
        return _debts.Values.Aggregate(Money.FromRubles(0), (sum, amount) => sum + amount);
    }

    public void AddTask(DeliveryTask task)
    {
        ArgumentNullException.ThrowIfNull(task);
        _tasks.Add(task);
    }

    public List<DeliveryTask> ArchiveTasks()
    {
        return _tasks.ToList();
    }

    public List<Money> CalculateLateFees(LateFeeCalculator calculator)
    {
        ArgumentNullException.ThrowIfNull(calculator);
        return _tasks.Select(task => calculator.FeeFor(task.OverdueDays)).ToList();
    }

    public int CountOverdueTasks()
    {
        return _tasks.Count(task => task.OverdueDays > _overdueLimitDays);
    }

    public void SetOverdueLimit(int overdueDays)
    {
        _overdueLimitDays = overdueDays;
    }

    public void RemoveReturnedTasks()
    {
        _tasks.RemoveAll(task => task.Returned);
    }

    public static Money TotalFees(ReadOnlySpan<Money> amounts)
    {
        var total = Money.FromRubles(0);
        foreach (var amount in amounts)
        {
            total += amount;
        }

        return total;
    }

    public static Money PaidAmount(Payment payment)
    {
        return payment switch
        {
            Cash cash => cash.Amount,
            Card card => card.Amount,
            Waiver => Money.FromRubles(0),
            _ => throw new ArgumentOutOfRangeException(nameof(payment)),
        };
    }

    public static string DescribePayment(Payment payment)
    {
        return payment switch
        {
            Cash cash => $"наличными {cash.Amount}",
            Card card => $"картой *{card.LastDigits} {card.Amount}",
            Waiver waiver => $"списан: {waiver.Reason}",
            _ => throw new ArgumentOutOfRangeException(nameof(payment)),
        };
    }
}
