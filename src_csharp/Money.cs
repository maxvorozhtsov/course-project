namespace CourierService;

public struct Money
{
    public int Rubles { get; set; }

    public int Kopecks { get; set; }

    public override string ToString()
    {
        return $"{Rubles} руб. {Kopecks:00} коп.";
    }
}
