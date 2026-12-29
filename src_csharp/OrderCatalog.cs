namespace CourierService;

public class OrderCatalog<T>
    where T : BaseOrder
{
    private readonly string _name;
    private readonly List<T> _items = new();

    public OrderCatalog(string name)
    {
        _name = name;
    }

    public string Name => _name;

    public int Size => _items.Count;

    public IReadOnlyList<T> Items => _items;

    public T this[int index] => _items[index];

    public void Add(T order)
    {
        ArgumentNullException.ThrowIfNull(order);
        _items.Add(order);
    }

    public double TotalCost()
    {
        var total = 0.0;
        foreach (var order in _items)
        {
            total += order.CalculateDeliveryCost();
        }

        return total;
    }

    public List<T> ReleaseAll()
    {
        var released = new List<T>(_items);
        _items.Clear();
        return released;
    }

    public void TakeAll<U>(OrderCatalog<U> other)
        where U : T
    {
        foreach (var order in other.ReleaseAll())
        {
            _items.Add(order);
        }
    }
}
