namespace CourierService;

public sealed class DeliveryLog : IDisposable
{
    private readonly string _title;
    private bool _isDisposed;

    public DeliveryLog(string title)
    {
        _title = title;
        Console.WriteLine($"[+] Журнал открыт: {_title}");
    }

    public void Write(string line)
    {
        if (_isDisposed)
        {
            throw new ObjectDisposedException(nameof(DeliveryLog));
        }

        Console.WriteLine($"  {line}");
    }

    public void Dispose()
    {
        if (_isDisposed)
        {
            return;
        }

        _isDisposed = true;
        Console.WriteLine($"[-] Журнал закрыт: {_title}");
    }
}
