using System.Globalization;

namespace CourierService;

public readonly struct Money : IEquatable<Money>, IComparable<Money>
{
    private readonly long _kopecks;

    public Money(long kopecks)
    {
        _kopecks = kopecks;
    }

    public long Kopecks => _kopecks;

    internal long RawKopecks => _kopecks;

    public static Money FromRubles(long rubles, int kopecks = 0)
    {
        return new Money(rubles * 100 + kopecks);
    }

    public static Money operator +(Money left, Money right)
    {
        return new Money(left._kopecks + right._kopecks);
    }

    public static Money operator *(Money price, long count)
    {
        return new Money(price._kopecks * count);
    }

    public static Money operator *(long count, Money price)
    {
        return price * count;
    }

    public static bool operator ==(Money left, Money right)
    {
        return left.Equals(right);
    }

    public static bool operator !=(Money left, Money right)
    {
        return !left.Equals(right);
    }

    public static bool operator <(Money left, Money right)
    {
        return left.CompareTo(right) < 0;
    }

    public static bool operator >(Money left, Money right)
    {
        return left.CompareTo(right) > 0;
    }

    public bool Equals(Money other)
    {
        return _kopecks == other._kopecks;
    }

    public override bool Equals(object? obj)
    {
        return obj is Money other && Equals(other);
    }

    public override int GetHashCode()
    {
        return _kopecks.GetHashCode();
    }

    public int CompareTo(Money other)
    {
        return _kopecks.CompareTo(other._kopecks);
    }

    public override string ToString()
    {
        return string.Format(CultureInfo.InvariantCulture, "{0},{1:D2} руб.", _kopecks / 100, _kopecks % 100);
    }
}
