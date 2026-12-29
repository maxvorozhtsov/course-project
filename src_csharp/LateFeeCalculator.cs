namespace CourierService;

public sealed class LateFeeCalculator
{
    private Func<int, Money> _policy;

    public LateFeeCalculator(Func<int, Money> policy)
    {
        _policy = policy ?? throw new ArgumentNullException(nameof(policy));
    }

    public Func<int, Money> Policy
    {
        get => _policy;
        set => _policy = value ?? throw new ArgumentNullException(nameof(value));
    }

    public Money FeeFor(int overdueDays)
    {
        return _policy(overdueDays);
    }
}
