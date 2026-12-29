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
        return _items.Sum(order => order.CalculateDeliveryCost());
    }

    public List<T> ReleaseAll()
    {
        var released = _items.ToList();
        _items.Clear();
        return released;
    }

    public void TakeAll<U>(OrderCatalog<U> other)
        where U : T
    {
        _items.AddRange(other.ReleaseAll());
    }
}
